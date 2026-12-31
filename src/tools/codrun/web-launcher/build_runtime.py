"""Build the Cascade runtime beside the existing game binary, using the title's normal pipeline."""
import argparse
import hashlib
import os
from pathlib import Path
import runpy
import shutil
import subprocess
import sys
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[3]
DUMP = ROOT / "library/nativ"
TITLE = "PCSB00232"
PIPELINE = ROOT / "port/nativ/pipeline/vitarecomp.py"


def digest(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").digest()


def regenerate(env):
    # The recompiler rewrites every translation unit. Keep cached objects when their input is identical.
    prior = {p: (p.stat(), digest(p)) for p in GENERATED.iterdir() if p.suffix in {".c", ".h"}}
    subprocess.run([sys.executable, "-I", PIPELINE, "recompile", TITLE], env=env, check=True)
    for path, (stat, fingerprint) in prior.items():
        if path.is_file() and digest(path) == fingerprint:
            os.utime(path, ns=(stat.st_atime_ns, stat.st_mtime_ns))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--phase", choices=("all", "regenerate", "build"), default="all")
    parser.add_argument("--base-library", type=Path, help="Separate installed 1.00 library with app0 and firmware. Keep 1.02 build products separate.")
    parser.add_argument("--base-input", type=Path, help="Verify and import the existing app0 into an isolated base build without duplicating its data.")
    parser.add_argument("--work-library", type=Path, help="Build using a separate prepared 1.02 library.")
    parser.add_argument("--stage", type=Path, help="Stage this executable without updating another library.")
    parser.add_argument("--title", choices=("PCSB00232", "PCSE00097", "PCSB00213", "PCSG00135"), default=TITLE)
    args = parser.parse_args()
    if args.base_input and not (args.base_library and args.stage and args.phase == "all"):
        parser.error("--base-input requires --base-library, --stage and --phase all")
    if args.base_library and not args.stage:
        parser.error("--base-library requires --stage so live libraries are never modified")
    if args.base_library and args.work_library:
        parser.error("Choose either a 1.00 base library or a 1.02 work library")
    subprocess.run([sys.executable, "-I", PIPELINE.with_name("cascade_pin_header.py")], check=True)
    TITLE, phase = args.title, args.phase
    library = (args.base_library or args.work_library or DUMP).resolve()
    edition = library / "decrypted" / TITLE
    GENERATED = edition / "recomp"
    if args.base_library:
        version_file = edition / "version"
        if (library == DUMP.resolve() or (edition / "patch0").exists()
                or not version_file.is_file() or version_file.read_text().strip() != "1.00"):
            parser.error("Use an isolated, installed 1.00 library without patch0")
    else:
        version_file = edition / "version"
        if TITLE not in ("PCSB00232", "PCSE00097") or not version_file.is_file() or version_file.read_text().strip() != "1.02":
            parser.error("Select the 1.02 shared or US build, or specify --base-library")
    version = ET.parse(Path(__file__).with_name("ReclassifiedShell.csproj")).findtext("./PropertyGroup/Version")
    if not version:
        raise SystemExit("Launcher version missing from project file")
    env = dict(os.environ, ATIV_DUMP=str(library), ATIV_WIN_TOOLCHAIN=str(ROOT / "x/toolchain/ativ-win"),
               RECOMP_CPU="generic", RECOMP_NO_PGO="1", RECOMP_BIN="cascade", JOBS="2" if args.base_input else "4",
               RECOMP_CFLAGS="-Wl,--no-insert-timestamp", RECLASSIFIED_VERSION=version)
    if phase != "build":
        if args.base_library:
            env["RECOMP_CFLAGS"] = "-O1 " + env["RECOMP_CFLAGS"]
            for step in ("import", "analyze"):
                source = [args.base_input.resolve(strict=True)] if args.base_input and step == "import" else []
                subprocess.run([sys.executable, "-I", PIPELINE, step, TITLE, *source], env=env, check=True)
        regenerate(env)
    if phase != "regenerate":
        if args.base_library:
            env["RECOMP_CFLAGS"] = "-O1 -Wl,--no-insert-timestamp"
        assets = args.stage.resolve() / "game-brand" if args.stage else ROOT / "x/launcher-webview/game-brand"
        assets.mkdir(parents=True, exist_ok=True)
        brand = ROOT / "port/nativ/assets/brand"
        font = Path(__file__).with_name("Onest-Regular.ttf")
        rc = assets / "game.rc"
        rc.write_text(f'1 ICON "{brand.as_posix()}/reclassified-app.ico"\n'
                      f'2 RCDATA "{brand.as_posix()}/png/reclassified-titlebar.png"\n'
                      f'3 RCDATA "{font.as_posix()}"\n', encoding="utf-8")
        windres = Path(env["ATIV_WIN_TOOLCHAIN"]) / "llvm-mingw/bin/x86_64-w64-mingw32-windres.exe"
        subprocess.run([windres, rc.name, "-O", "coff", "-o", "game.res.o"], cwd=assets, check=True)
        env["RECLASSIFIED_ICON_OBJECT"] = str(assets / "game.res.o")
        if args.stage:
            name = f"game_cascade_{TITLE}_100.exe" if args.base_library else (
                "game_cascade_us.exe" if TITLE == "PCSE00097" else "game_cascade.exe")
            contract = runpy.run_path(str(ROOT / "tools/codrun/fsr-sdk/package_contract.py"))
            before = contract["sources"](name)
        subprocess.run([sys.executable, "-I", PIPELINE, "build", TITLE], env=env, check=True)
        if args.stage:
            dest = args.stage.resolve() / name
            src = GENERATED / "game_cascade.exe"
            if src.resolve() != dest:
                pending = dest.with_suffix(".tmp")
                shutil.copyfile(src, pending)
                if digest(src) != digest(pending):
                    raise SystemExit("Executable changed during staging")
                pending.replace(dest)
            contract["stamp"](dest, before)
