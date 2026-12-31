"""Build the portable desktop components from this source directory on Windows."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import zipfile

ROOT = Path(__file__).resolve().parent
SHELL = ROOT / 'tools/codrun/web-launcher'
PORTABLE = ROOT / 'portable'
VERSION = (ROOT / 'VERSION').read_text('ascii').strip()
BASE_SHA = 'eb103fd4f99133c4b29de535daef209ed24b2bf9360f41d11829624bc3a0685b'
INDEX = 'Reclassified/App/Bin/LauncherWeb/index.html'


def sha(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def externalize(page):
    """Separate UI code from the artwork, font data and game trophy strings."""
    blobs = {}
    def slot(value):
        digest = hashlib.sha256(value.encode('utf8')).hexdigest()
        blobs[digest] = value
        return '@@ASSET_' + digest + '@@'
    for key in ('const catalogue = ', 'const launcherTranslations={trophies:'):
        if page.count(key) != 1:
            raise ValueError('Unexpected translation layout')
        start = page.index(key) + len(key)
        _, length = json.JSONDecoder().raw_decode(page[start:])
        page = page[:start] + slot(page[start:start+length]) + page[start+length:]
    # Localized dictionaries also contain strings from the platform's trophy data.
    # Preserve the loader and recover its data only from the pinned local resource pack.
    def messages(match):
        value=re.sub(r'(?<![\d.])0\.0\.1(?![\d.])',VERSION,match[1])
        return 'JSON.parse('+slot(value)+')'
    lines=page.split('\n')
    for idx,line in enumerate(lines):
        if line.startswith('const launcherTranslations='):
            lines[idx],count=re.subn(r'JSON\.parse\(("(?:[^"\\]|\\.)*")\)',messages,line)
            if count!=6:
                raise ValueError('Unexpected message dictionary count '+str(count))
    page='\n'.join(lines)
    page = re.sub(r'data:[a-zA-Z0-9.+/-]+;base64,[A-Za-z0-9+/=]+',
                  lambda match: slot(match[0]), page)
    return page, blobs


def render(base):
    if sha(base) != BASE_SHA:
        raise ValueError('Wrong Windows 0.0.1 package')
    with zipfile.ZipFile(base) as archive:
        _, pool = externalize(archive.read(INDEX).decode('utf8'))
    template = (ROOT/'web/index.html.in').read_text('utf8')
    return re.sub(r'@@ASSET_([a-f0-9]{64})@@',lambda match:pool[match[1]],template)


def build(out, llvm, base=None, packages=None):
    if os.name != 'nt' or not re.fullmatch(r'\d+\.\d+\.\d+',VERSION):
        raise SystemExit('Use Windows and an x.y.z version')
    out = out.resolve()
    out.mkdir(parents=True,exist_ok=False)
    native = out/'App/Bin'
    native.mkdir(parents=True)
    obj = out.parent/(out.name+'-objects')
    obj.mkdir()
    data = (PORTABLE/'version.rc.in').read_text('utf8')
    data = data.replace('@ICON@',(ROOT/'port/nativ/assets/brand/reclassified-app.ico').as_posix())
    (obj/'version.rc').write_text(data.replace('@TUPLE@',VERSION.replace('.',',')).replace('@VERSION@',VERSION),'utf8')
    subprocess.run([llvm/'x86_64-w64-mingw32-windres.exe','version.rc','-O','coff','-o','icon.o'],cwd=obj,check=True)
    subprocess.run([llvm/'x86_64-w64-mingw32-gcc.exe','-Wall','-O2','-static','-s','-municode','-mwindows',
        '-DRECLASSIFIED_SDK',PORTABLE/'portable.c','icon.o','-o',out/'Reclassified.exe'],cwd=obj,check=True)
    project=SHELL/'ReclassifiedShell.csproj'
    subprocess.run(['dotnet','publish',project,'-c','Release','-r','win-x64','--self-contained','true',
        '--artifacts-path',obj/'artifacts','-o',obj/'publish','-p:PublishSingleFile=true',
        '-p:UseSharedCompilation=false','-p:IncludeNativeLibrariesForSelfExtract=true','-p:DebugType=none',
        '-p:DebugSymbols=false','-p:Version='+VERSION,
        *(['-p:NuGetAudit=false','--source',packages] if packages else [])],
        env=dict(os.environ,MSBUILDDISABLENODEREUSE='1'),check=True)
    for name in ('LauncherShell.exe','WebView2Loader.dll'):
        shutil.copyfile(obj/'publish'/name,native/name)
    shutil.copyfile(ROOT/'recomplauncher.json',out/'recomplauncher.json')
    if base:
        (native/'LauncherWeb').mkdir()
        (native/'LauncherWeb/index.html').write_bytes(render(base).encode('utf8'))


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out',type=Path,required=True)
    parser.add_argument('--llvm',type=Path,required=True,help='Path to the LLVM-MinGW bin directory')
    parser.add_argument('--base-zip',type=Path,help='Local 0.0.1 Windows ZIP for the web resources')
    parser.add_argument('--packages',type=Path,help='Optional offline NuGet source')
    args=parser.parse_args()
    build(args.out,args.llvm.resolve(),args.base_zip,args.packages)
