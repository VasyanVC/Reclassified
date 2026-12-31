"""Reclassified's fixed retail inputs, independent of user-selected paths and labels."""
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path

PINS = json.loads(Path(__file__).with_name("cascade_pins.json").read_text(encoding="utf-8"))
GAMES = PINS["games"]
PUP = "6ef6dc8da6db026f28647713e473486d770087a605c52a8d751bfca7478386cf"


def check(path, expected):
    path = Path(path)
    if not path.is_file():
        raise ValueError(f"Missing required file: {path.name}")
    with path.open("rb") as stream:
        actual = hashlib.file_digest(stream, "sha256").hexdigest()
    if actual not in (expected if isinstance(expected, list) else [expected]):
        raise ValueError(f"Unsupported or modified file: {path.name}")


def check_all(pairs):
    """Verify independent pinned files concurrently; raise the first failure in pin order."""
    pairs = [(Path(path), digest) for path, digest in pairs]
    if len(pairs) <= 1:
        for path, digest in pairs:
            check(path, digest)
        return
    with ThreadPoolExecutor(max_workers=min(8, len(pairs))) as pool:
        futures = [(path, pool.submit(check, path, digest)) for path, digest in pairs]
        for path, future in futures:
            future.result()


def firmware(root):
    check_all([(Path(root) / name, digest) for name, digest in PINS["firmware"].items()])


def component(root, title, part):
    if title not in GAMES:
        raise ValueError("Unsupported game edition")
    pins = GAMES[title]["parts"][part]
    root = Path(root)
    check_all([(root / name, digest) for name, digest in pins.items()])
    for folder in ("sce_module", "audio", "video", "misc"):
        for path in (root / folder).rglob("*"):
            if path.is_file() and path.relative_to(root).as_posix() not in pins:
                raise ValueError(f"Unexpected game data: {path.name}")
    for path in root.iterdir():
        if path.suffix.lower() in {".elf", ".self", ".suprx", ".img", ".psa"} and path.name not in pins:
            raise ValueError(f"Unexpected game file: {path.name}")


def images(root, title, version, entry):
    if title not in GAMES or version not in GAMES[title]["versions"]:
        raise ValueError("Unsupported game or version")
    row = GAMES[title]["versions"][version]
    if int(row["entry"], 16) != entry:
        raise ValueError("Unsupported program entry")
    check_all([(Path(root) / name, digest) for name, digest in row["images"].items()])


def installed(root, title, version):
    """Check original inputs too when the runtime mounts a separate merged tree."""
    if version != "1.02":
        return
    root = Path(root)
    pairs = []
    for part in ("app0", "patch0"):
        for name, digest in GAMES[title]["parts"][part].items():
            original = root / part / name
            effective = root / "app0_patched" / name
            # The packaged runtime hashes the mounted file before opening the game.
            if not original.samefile(effective):
                pairs.append((original, digest))
    check_all(pairs)
