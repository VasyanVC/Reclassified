"""Build a local development folder with dependencies from the pinned Windows package."""
import argparse
import ast
import hashlib
import json
from pathlib import Path
import shutil
import sys
import zipfile

sys.path.insert(0, str(Path(__file__).resolve().parent))
import build


def labels(data):
    """Update the window labels and manifest in the pinned 0.0.1 player files."""
    for old in (b'Reclassified   Version 0.0.1\0', b'\0Version 0.0.1\0',
                b'Reclassified.Player" version="0.0.1.0"'):
        new = old.replace(b'0.0.1', b'0.0.2')
        if len(new) != len(old) or data.count(old) != 1 or new in data:
            raise ValueError('Unexpected player metadata')
        data = data.replace(old, new)
    return data


def write_json(path, value):
    path.write_bytes((json.dumps(value, ensure_ascii=False, indent=2) + '\n').encode())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--base-zip', type=Path, required=True)
    parser.add_argument('--out', type=Path, required=True)
    parser.add_argument('--llvm', type=Path, required=True)
    parser.add_argument('--packages', type=Path)
    args = parser.parse_args()
    base = args.base_zip.resolve()
    out = args.out.resolve()
    if out.is_relative_to(build.ROOT.parent) or out.exists():
        parser.error('Choose a new folder outside the checkout')
    if build.VERSION != '0.0.2' or build.sha(base) != build.BASE_SHA:
        parser.error('Expected source 0.0.2 and the original Windows x64 0.0.1 archive')
    build.build(out, args.llvm.resolve(), base, args.packages)
    app = out/'App'
    native = app/'Bin'
    route = Path('pipeline/cascade_source.py')
    router = build.ROOT/'port/nativ'/route
    pins = next(ast.literal_eval(n.value) for n in ast.parse(router.read_bytes()).body
                if isinstance(n, ast.Assign) and getattr(n.targets[0], 'id', '') == 'RUNTIME_PINS')
    files = {'LauncherShell.exe', 'WebView2Loader.dll', 'LauncherWeb/index.html'}
    players = set()
    with zipfile.ZipFile(base) as archive:
        for entry in archive.infolist():
            rel = Path(entry.filename).relative_to('Reclassified')
            dest = (out/rel).resolve()
            if not dest.is_relative_to(out):
                raise ValueError('Invalid package path')
            if entry.is_dir():
                dest.mkdir(parents=True, exist_ok=True)
                continue
            if dest == out/'Reclassified.exe' or dest in {native/f for f in files}:
                continue
            dest.parent.mkdir(parents=True, exist_ok=True)
            if dest == app/'Nativ'/route:
                # Match the pinned package's Windows line endings after a Git checkout.
                dest.write_bytes(router.read_text('utf8').replace('\n', '\r\n').encode())
            elif dest.parent == native and dest.name in pins:
                data = labels(archive.read(entry))
                if hashlib.sha256(data).hexdigest() != pins[dest.name]:
                    raise ValueError('Player does not match the source manifest')
                dest.write_bytes(data)
                players.add(dest.name)
            else:
                with archive.open(entry) as src, dest.open('xb') as f:
                    shutil.copyfileobj(src, f)
    if len(players) != 6 or players != set(pins):
        raise ValueError('Incomplete runtime set')
    manifest = native/'manifest.json'
    info = json.loads(manifest.read_bytes())
    info['release'] = build.VERSION
    for name in files | players:
        target = native/name
        info['files'][name].update(sha256=build.sha(target), bytes=target.stat().st_size)
    write_json(manifest, info)
    meta = app/'build-info.json'
    value = json.loads(meta.read_bytes())
    value.update(version=build.VERSION, localUseOnly=True, status='PRIVATE PREVIEW', source_release='0.0.1')
    write_json(meta, value)
    print('Local development launcher ready at', out/'Reclassified.exe')


if __name__ == '__main__':
    main()
