"""Identify the selected local copy before handing it to the existing game pipeline."""
import hashlib
import json
import os
from pathlib import Path, PureWindowsPath
import shutil
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import packs
import vitarecomp
import cascade_identity

TITLE = "PCSB00232"
US_TITLE = "PCSE00097"
JP_TITLE = "PCSG00135"
JP_HASHES = {'app0': '5c193e368c340f63a70167603ba4968455b101b50f81739a482adb4aa95ba818', 'patch0': '2f7b229b9f4baacf440486c671b758e5bd9662621c7622c95fe129a99db4dfbb'}
EU_TITLE = "PCSB00213"
EU_HASHES = {"app0": "87a69abf822985a83e65fa2da81714f18bcc53ed0b5981001fe2a4b764e0cf1a",
             "patch0": "0be3ea4f0d97755af968318de6d05f6ebfcd6714fb74cfb93cd7f2d7e1f442f4"}
US_HASHES = {"app0": "91d6854e58b66d6d9ee45da134795abf5026a3d4acd13f623b79c26ff716596b",
             "patch0": "09823be740f3aa1a7297fa4f35c432e6a204b08abae215568e5ec5fb07189682"}
EDITIONS = {EU_TITLE, TITLE, US_TITLE, JP_TITLE}
SEVEN_ZIP = Path(__file__).resolve().parents[1] / "7zip" / "7z.exe"
ARCHIVE_LIMIT = 8 * 1024**3


# 7-Zip lists these fields for ordinary RAR entries as well. Only the exact
# empty targets and explicit absence of an alternate stream mean regular data.
ABSENT_ARCHIVE_REFERENCES = frozenset({
    ("Symbolic Link", ""), ("Hard Link", ""), ("Copy Link", ""), ("Alternate Stream", "-"),
})


def has_archive_reference(fields):
    return any((key, value) not in ABSENT_ARCHIVE_REFERENCES
               and any(word in key.lower() for word in ("link", "stream", "reparse"))
               for key, value in fields.items())


def archive_members(path):
    result = subprocess.run([SEVEN_ZIP, "l", "-slt", "-ba", "-sccUTF-8", "-p-", "--", path],
                            capture_output=True, encoding="utf-8", check=True, timeout=60)
    if len(result.stdout) > 24 * 1024**2:
        raise ValueError("Too many archive records")
    members, entries, total = [], set(), 0
    for block in result.stdout.strip("\n").split("\n\n"):
        pairs = [line.split(" = ", 1) for line in block.splitlines()]
        if any(len(pair) != 2 for pair in pairs):
            raise ValueError("Invalid archive listing")
        fields = dict(pairs)
        name, size = fields.get("Path", ""), fields.get("Size", "")
        member = PureWindowsPath(name)
        if (len(fields) != len(pairs) or not name or not size.isdecimal() or member.anchor or
            any(part in ("", ".", "..") or os.path.isreserved(part) for part in name.replace("\\", "/").split("/")) or
            fields.get("Encrypted", "-") != "-" or
            has_archive_reference(fields) or
            any(mode.startswith("l") and len(mode) == 10 for mode in fields.get("Attributes", "").split())):
            raise ValueError("Archive contains an unsafe or encrypted entry")
        folded = str(member).casefold()
        if folded in entries:
            raise ValueError("Archive contains duplicate paths")
        entries.add(folded)
        total += int(size)
        if len(entries) > 50000 or total > ARCHIVE_LIMIT:
            raise ValueError("Archive exceeds the import limit")
        if member.name.lower() == "param.sfo" and member.parent.name.lower() == "sce_sys":
            members.append(member.parent.parent)
        elif member.suffix.lower() == ".pkg":
            members.append(member)
    return list(dict.fromkeys(members)), total


def validate_source(kind, title, version):
    if kind not in {"game", "update"} or title not in EDITIONS:
        raise ValueError("Expected a local Black Ops Declassified game or update")
    if version != {"game": "1.00", "update": "1.02"}[kind]:
        raise ValueError(f"Expected {title} base 1.00 or update 1.02")


def inspect_archive(path):
    if not SEVEN_ZIP.is_file():
        raise ValueError("7-Zip is required to open this archive")
    members, total = archive_members(path)
    if not members:
        raise ValueError("Archive contains no PS Vita packages or game folders")
    if shutil.disk_usage(tempfile.gettempdir()).free < total + 256 * 1024**2:
        raise ValueError("Not enough space to unpack the game archive")
    temp = Path(tempfile.mkdtemp(prefix="reclassified-source-")).resolve()
    try:
        subprocess.run([SEVEN_ZIP, "x", "-y", "-aos", "-sccUTF-8", "-p-", f"-o{temp}", "--", path],
                       stdout=subprocess.DEVNULL, check=True, timeout=300)
        for item in temp.rglob("*"):
            if item.is_symlink() or item.is_junction() or not item.resolve().is_relative_to(temp):
                raise ValueError("Archive tried to create a link outside the import folder")
        sources = []
        for member in members:
            candidate = temp.joinpath(*member.parts)
            kind, title, version, _, _ = packs.identity(str(candidate))
            if kind in {"game", "update"}:
                # Check the whole selection before advertising or staging its base.
                validate_source(kind, title, version)
                sources.append(dict(kind=kind, title=title, version=version, path=str(candidate)))
        if not sources or len({s['title'] for s in sources}) != 1 or len({s['kind'] for s in sources}) != len(sources):
            raise ValueError("Choose an archive containing one edition and at most one base game and one update")
        return dict(directory=str(temp), sources=sources)
    except BaseException:
        if temp.parent == Path(tempfile.gettempdir()).resolve() and temp.name.startswith("reclassified-source-"):
            shutil.rmtree(temp)
        raise


def edition_hashes(title):
    return {TITLE: {"app0": "10cee511450ec0ded2aae97ee722b90fc0fb74021918b0684176cdee76537fc0",
                      "patch0": "96ed6a748c1289b6a1cf64a486c9275a77100c673353a1531f0651d8f87319f0"}, US_TITLE: US_HASHES, EU_TITLE: EU_HASHES, JP_TITLE: JP_HASHES}[title]


def stage_folder(source, dest, kind, title):
    # This particular dump has an original program and separate loader files.
    # Only import the original program, normal modules and game data.
    folder = "app0" if kind == "game" else "patch0"
    original = source / "mai_moe/eboot_origin.bin"
    prepared = source / "eboot.bin.elf"
    if not prepared.is_file() and not original.is_file():
        raise ValueError("Expected PCSB00213 folder with original eboot")
    dest.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=dest) as scratch:
        tmp = Path(scratch)
        data = tmp / "data"
        data.mkdir()
        if prepared.is_file():
            shutil.copyfile(prepared, data / "eboot.bin.elf")
            if (source / "eboot.bin").is_file():
                shutil.copyfile(source / "eboot.bin", data / "eboot.bin")
            if (source / "sce_module").is_dir():
                shutil.copytree(source / "sce_module", data / "sce_module")
        else:
            shutil.copyfile(original, data / "eboot.bin")
            modules = data / "sce_module"
            modules.mkdir()
            for module in ("libc", "libfios2", "libult"):
                name = module + ".suprx"
                shutil.copyfile(source / "sce_module" / name, modules / name)
            subprocess.run([sys.executable, "-I", HERE.parent / "decrypt/fself2elf.py", data, data], check=True)
        if hashlib.sha256((data / "eboot.bin.elf").read_bytes()).hexdigest() != edition_hashes(title)[folder]:
            raise ValueError(f"Unsupported {title} program")
        for name in ("audio", "video", "misc", "sce_sys"):
            if (source / name).is_dir():
                shutil.copytree(source / name, data / name, ignore=shutil.ignore_patterns("work.bin","*.rif","*.key","*.pem","*.pfx"))
        asset = "build.psa" if kind == "game" else "patch1.psa"
        shutil.copyfile(source / asset, data / asset)
        cascade_identity.component(data, title, folder)
        target = dest / folder
        if target.exists():
            target.rename(tmp / "previous")
        try:
            data.rename(target)
        except OSError:
            if (tmp / "previous").exists():
                (tmp / "previous").rename(target)
            raise


def prepare_region(dest, title):
    hashes = edition_hashes(title)
    if not (dest / "patch0").exists():
        hashes = {"app0": hashes["app0"]}
    for folder, digest in hashes.items():
        root = dest / folder
        elf = root / "eboot.bin.elf"
        if not elf.is_file() or hashlib.sha256(elf.read_bytes()).hexdigest() != digest:
            raise ValueError(f"Invalid {title} {folder} executable")
    for folder, name in (("app0", "build.psa"), ("patch0", "patch1.psa")):
        if folder in hashes and not (dest / folder / name).is_file():
            raise ValueError(f"Missing {title} asset: {name}")
    voice = "ja" if title == JP_TITLE else "ru" if title == TITLE else "en"
    if not any((dest / folder / f"audio/vo/vo_ops_{voice}.fsb").is_file() for folder in hashes):
        raise ValueError(f"Missing {title} voice bank ({voice})")
    subprocess.run([sys.executable, "-I", str(HERE / "vitarecomp.py"), "import", title], check=True)
    game = vitarecomp.Game(title, "run")
    out = dest / "recomp"
    tools = Path(vitarecomp.RECOMPILER)
    with tempfile.TemporaryDirectory(dir=out) as staging:
        tmp = Path(staging)
        for i, module in enumerate([*game.MODS, ""]):
            name = module or game.BASE
            elf = game.modelf(module) if module else str(dest / "elf" / game.ELF)
            base = ["--base", hex(game.mod_base(i)), "--var-base", hex(0xfff80000 + 0x8000*i)] if module else []
            data = tmp / (name + ".json")
            subprocess.run([sys.executable, "-I", tools / "analyze.py", elf, data, "--image-only",
                            *base, *game.links(module)], check=True, cwd=tools)
            subprocess.run([sys.executable, "-I", tools / "mkimage.py", data, tmp / (name + ".img"), elf,
                            *(["--module"] if module else [])], check=True, cwd=tools)
        entry = json.loads(data.read_text())["functions"]["module_start"]
        (tmp / "cascade.entry").write_text(f"{entry:x}", encoding="ascii")
        cascade_identity.images(tmp, title, game.VERSION, entry)
        for image in tmp.glob("*.img"):
            image.replace(out / image.name)
        (tmp / "cascade.entry").replace(out / "cascade.entry")


RUNTIME_PINS = {'game_cascade.exe': '9502f2f1b3f218980197c1533fc7c60fb3b3c298f841a282ebfba9c735732bdc', 'game_cascade_us.exe': '2f3f3ef2ba6f5393246c44c67aa3ac3400d81a446547ade9913476af84e19a9c', 'game_cascade_PCSB00232_100.exe': 'f76a7465f5237b72f0cae87005f89053ec125c715e0bdb3c71af095baf9c1bff', 'game_cascade_PCSB00213_100.exe': '13ed820f5f12effa8fab7cfe64fee6c9965e9b45b2c4b4434ac2ac8d0de41ee3', 'game_cascade_PCSE00097_100.exe': '830bf95d85927bde7af301ec8fa9761606fdaf66328d044efb10928bcaae0906', 'game_cascade_PCSG00135_100.exe': 'b6c39fbc05120daad0227b9a003113e097b9ca1334d514b27369affbba268eae'}

def verify_runtime(title, updated):
    suffix = ("_us" if title == "PCSE00097" else "") if updated else f"_{title}_100"
    name = "game_cascade" + suffix + ".exe"
    path = HERE.parent.parent / "Bin" / name
    if name not in RUNTIME_PINS or not path.is_file():
        raise ValueError(f"Missing {name}. Extract the full ZIP again.")
    with path.open("rb") as stream:
        if hashlib.file_digest(stream, "sha256").hexdigest() != RUNTIME_PINS[name]:
            raise ValueError(f"Invalid {name}. Extract the full ZIP again.")


def main(args):
    verb, source = args
    path = Path(source).resolve(strict=True)
    if verb == "archive":
        if not path.is_file() or path.suffix.casefold() not in {".zip", ".7z", ".rar"}:
            raise ValueError("Expected a ZIP, 7z or RAR archive")
        print("archive-result " + json.dumps(inspect_archive(path)))
        return
    kind, title, version, _, _ = packs.identity(str(path))
    validate_source(kind, title, version)
    if verb == "check":
        if (path / "eboot.bin.elf").is_file():
            cascade_identity.component(path, title, "app0" if kind == "game" else "patch0")
        print(f"{kind} {title} {version}")
        return
    if verb not in {"stage", "install"}:
        raise ValueError("Unknown source operation")
    dest = Path(vitarecomp.DUMP).resolve() / "decrypted" / title
    verify_runtime(title, verb == "stage" or kind == "update" or (dest / "patch0").is_dir())
    command = [sys.executable, "-I", str(HERE / "vitarecomp.py")]
    installed = [(dest / name).resolve() for name in ("app0", "app0_patched", "patch0")]
    if path not in installed:
        if path.is_relative_to(dest) or dest.is_relative_to(path):
            raise ValueError("Select the game folder, not its library")
        if (path / "eboot.bin.elf").is_file() or (title == EU_TITLE and (path / "mai_moe/eboot_origin.bin").is_file()):
            stage_folder(path, dest, kind, title)
        else:
            subprocess.run([*command, "add", str(path), "--no-build"], check=True)
    if verb == "stage":
        return
    if not (dest / "app0").is_dir():
        raise ValueError("Install the base game, then its update")
    cascade_identity.firmware(Path(vitarecomp.DUMP) / "firmware" / "3.74")
    prepare_region(dest, title)


if __name__ == "__main__":
    try:
        main(sys.argv[1:])
    except (OSError, ValueError, subprocess.SubprocessError) as error:
        print(str(error), file=sys.stderr)
        sys.exit(1)
