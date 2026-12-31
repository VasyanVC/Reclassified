"""Keep two built-in FSR algorithms, mode selection and preview images in sync.

Local build receipts catch stale objects. They do not authenticate publishers.
"""
import hashlib
import json
from pathlib import Path
import runpy

ROOT = Path(__file__).resolve().parents[3]
WEB = ROOT / 'tools/codrun/web-launcher'
PORT = ROOT / 'port/nativ'
GFX = PORT / 'runtime/gfx'
VERSIONS = ('3.1.6', '2.3.4')
CONFIG = {'versions': list(VERSIONS), 'default': VERSIONS[0], 'implementation': 'built-in'}
SDL_SHA = '8d6167e6d27e27e640deb0b259445d606ec011c63e580396dff76fd8d46f9631'
SELECTOR = b'RECOMP_CODBOD_FSR_VERSION'
RUNTIMES = ('game_cascade.exe', 'game_cascade_us.exe', *(
    'game_cascade_' + title + '_100.exe' for title in
    ('PCSB00232', 'PCSB00213', 'PCSE00097', 'PCSG00135')))


def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def sources(name):
    if name == 'Launcher.exe':
        files = [PORT/'launcher/hub.cpp', PORT/'launcher/codbod_web_settings.h']
    elif name in RUNTIMES:
        files = [GFX/f for f in ('gfx_gpu.c', 'codbod_fsr_grid.h', 'usse_spirv.c', 'usse.c', 'usse.h',
            'fsr/fsr.c', 'fsr/fsr.h', 'fsr2/fsr2.inc', 'codbod_fsr_camera.h',
            'fsr_shaders.h', 'fsr2_shaders.h')]
        for base in (GFX/'fsr', GFX/'fsr2'):
            files.extend(sorted((base/'passes').glob('*.glsl')))
            files.extend([base/'clears.glsl', base/'build_spirv.py'])
            files.extend(sorted(base.glob('*callbacks_nativ.h')))
        files.extend(sorted((PORT/'third_party/fidelityfx/gpu').rglob('*.h')))
    else:
        raise ValueError(f'Unrecognized FSR build target {name}')
    return {p.relative_to(ROOT).as_posix(): sha(p) for p in files}


def receipt_path(path):
    return path.with_name(path.name + '.fsr.json')


def verify_program(path):
    markers = {SELECTOR, *(v.encode() for v in VERSIONS)}
    if path.name in RUNTIMES:
        markers.update((b'fsr2_accumulate', b'prepare_reactivity'))
    legacy = (b'reclassified.fsr.vulkan.callbacks.', b'amd_fidelityfx_upscaler_vk.dll')
    with path.open('rb') as stream:
        tail = b''
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            block = tail + chunk
            if any(m in block for m in legacy):
                raise ValueError(f'Obsolete FSR provider in {path.name}')
            markers = {m for m in markers if m not in block}
            tail = block[-64:]
    if markers:
        raise ValueError(f'FSR build mismatch in {path.name}, missing {sorted(markers)}')


def verify_payload(inputs):
    if sha(inputs['SDL3.dll']) != SDL_SHA:
        raise ValueError('Use the pinned stock SDL runtime')
    if any(Path(name).name.lower().startswith(('amd_fidelityfx', 'amd_fsr', 'amd-fsr-', 'ffx_fsr')) for name in inputs):
        raise ValueError('An external FSR provider was included')


def stamp(path, before):
    if sources(path.name) != before:
        raise ValueError(f'FSR inputs changed while building {path.name}. Rebuild.')
    verify_program(path)
    body = dict(name=path.name, inputs=before, sha256=sha(path))
    dest = receipt_path(path)
    tmp = dest.with_suffix('.new')
    with tmp.open('x', encoding='utf-8', newline='\n') as stream:
        stream.write(json.dumps(body, indent=2) + '\n')
    tmp.replace(dest)


def verify_binary(path):
    if path.is_symlink() or not path.is_file():
        raise ValueError(f'Missing executable {path.name}')
    verify_program(path)
    receipt = json.loads(receipt_path(path).read_bytes())
    if receipt != dict(name=path.name, inputs=sources(path.name), sha256=sha(path)):
        raise ValueError(f'Stale FSR build receipt for {path.name}')


def verify_page(page, scenes):
    if len(scenes) != 10 or any(len(s['frames']) != 111 for s in scenes):
        raise ValueError('Missing five-mode FSR captures')
    index = 'const graphicsGallery = ' + json.dumps(scenes,separators=(',', ':')) + ';'
    versions = json.dumps(VERSIONS, separators=(',', ':')).replace('"', "'")
    selectors = (f"fsrVersion:choice('fsrVersion','codbod_fsr_version',{versions},'')",
                 f"'{VERSIONS[0]}',{versions}]", 'function fsrChoices() { return [0,1,3,4,2]; }')
    if page.count(index) != 1 or any(page.count(marker) != 1 for marker in selectors):
        raise ValueError('The launcher page does not match the five-mode gallery')
    if not all(name in page for name in ('data-proof-reference', 'data-proof-previous',
                                        'data-proof-current', 'data-quality=', 'active-preset', 'data-shadow-choice')):
        raise ValueError('Missing comparison or simplified graphics controls')


def verify_set(inputs):
    verify_payload(inputs)
    for name in ('Launcher.exe', *RUNTIMES):
        if inputs[name].name != name:
            raise ValueError(f'Incorrect FSR executable for {name}')
        verify_binary(inputs[name])
    gallery = runpy.run_path(str(WEB/'graphics_gallery.py'))
    scenes, photos = gallery['read_gallery']()
    verify_page(inputs['LauncherWeb/index.html'].read_text(encoding='utf-8'), scenes)
    for name, original in photos.items():
        path = inputs['LauncherWeb/on-demand/' + name]
        if sha(original) != sha(path):
            raise ValueError(f'Mismatched gallery asset {name}')


if __name__ == '__main__':
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('runtimes', type=Path)
    parser.add_argument('--base-only', action='store_true', help='Preflight before rebuilding the two updated editions')
    args = parser.parse_args()
    try:
        for name in RUNTIMES[2:] if args.base_only else RUNTIMES:
            verify_binary(args.runtimes/name)
    except (ValueError, KeyError, OSError) as exc:
        parser.error(f'{exc}. See tools/codrun/fsr-sdk/README.md for the matching build inputs.')
    print('FSR packaging inputs passed preflight.')
