"""Build Project Nativ's Dear ImGui launcher on Windows (port of launcher/build.sh, TARGET=windows).

Reads the pinned fork under port/nativ without modifying it; all outputs go to x/instr16/launcher.
Requires the workspace Windows toolchain (x/toolchain/ativ-win: llvm-mingw + SDL3).

Usage:
  python -I tools/codrun/build_launcher.py [--out x/instr16/launcher/nativ.exe] [--check]
"""
from __future__ import annotations

import argparse
import hashlib
import os
import runpy
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

WS = Path(__file__).resolve().parents[2]
FORK = WS / "port/nativ"
OUT_DIR = WS / "x/instr16/launcher"
OBJ_DIR = WS / "x/instr16/obj_win"


def toolchain() -> dict[str, Path]:
    wt = Path(os.environ.get("ATIV_WIN_TOOLCHAIN") or WS / "x/toolchain/ativ-win")
    bin_dir = wt / "llvm-mingw/bin"
    sdl = wt / "SDL3/x86_64-w64-mingw32"
    found = {
        "cxx": bin_dir / "x86_64-w64-mingw32-clang++.exe",
        "windres": bin_dir / "x86_64-w64-mingw32-windres.exe",
        "sdl_include": sdl / "include",
        "sdl_lib": sdl / "lib/libSDL3.dll.a",
        "sdl_dll": sdl / "bin/SDL3.dll",
    }
    missing = [str(p) for p in found.values() if not p.exists()]
    if missing:
        raise SystemExit("missing Windows launcher toolchain: " + ", ".join(missing))
    return found


def run(cmd: list[str], **kw) -> subprocess.CompletedProcess:
    print("  $", " ".join(str(c) for c in cmd[:4]), "…")
    return subprocess.run([str(c) for c in cmd], capture_output=True, text=True, errors="replace", **kw)


def _dep_list(path: Path) -> list[Path] | None:
    try:
        text = Path(str(path) + ".d").read_text(encoding="utf-8", errors="replace")
        deps = text.replace("\\\n", " ").split(": ", 1)[1]
    except (OSError, IndexError):
        return None
    return [Path(d.replace("\\ ", " ")) for d in deps.strip().split() if d]


def _made_from(paths: list[Path]) -> str:
    out = []
    for path in paths:
        try:
            st = path.stat()
            out.append(f"{path}\t{st.st_mtime_ns}\t{st.st_size}")
        except OSError:
            out.append(f"{path}\t-")
    return "\n".join(out) + "\n"


def _object_current(obj: Path, cmd: list[str]) -> bool:
    try:
        if Path(str(obj) + ".cmd").read_text(encoding="utf-8") != "\0".join(cmd):
            return False
        deps = _dep_list(obj)
        if deps is None:
            return False
        return obj.is_file() and Path(str(obj) + ".from").read_text(encoding="utf-8") == _made_from(deps)
    except OSError:
        return False


def compile_objects(tc: dict[str, Path], cxxflags: list[str], imflags: list[str]) -> list[Path]:
    imgui = FORK / "third_party/imgui"
    sources = [imgui / "imgui.cpp", imgui / "imgui_draw.cpp", imgui / "imgui_tables.cpp",
               imgui / "imgui_widgets.cpp", imgui / "backends/imgui_impl_sdl3.cpp",
               imgui / "backends/imgui_impl_sdlgpu3.cpp"]
    c_sources = [FORK / "third_party/nativ-sync/nsync_proto.c",
                 FORK / "third_party/monocypher/monocypher.c"]
    OBJ_DIR.mkdir(parents=True, exist_ok=True)
    objs: list[Path] = []
    jobs: list[tuple[Path, list[str], Path, list[str]]] = []
    for src in sources:
        obj = OBJ_DIR / (src.stem + ".o")
        objs.append(obj)
        cmd = [str(tc["cxx"]), "-c", *cxxflags, *imflags, str(src), "-o", str(obj)]
        if not _object_current(obj, cmd):
            jobs.append((src, cxxflags + imflags, obj, cmd))
    for src in c_sources:
        obj = OBJ_DIR / (src.stem + ".o")
        objs.append(obj)
        flags = ["-x", "c", "-O2", "-std=c99", "-I", str(FORK / "third_party/monocypher")]
        cmd = [str(tc["cxx"]), "-c", *flags, str(src), "-o", str(obj)]
        if not _object_current(obj, cmd):
            jobs.append((src, flags, obj, cmd))

    def build_one(job: tuple[Path, list[str], Path, list[str]]) -> tuple[bool, Path, str]:
        src, flags, obj, cmd = job
        dep = Path(str(obj) + ".d")
        argv = [cmd[0], "-MMD", "-MF", str(dep), "-MT", str(obj), *cmd[1:]]
        proc = run(argv)
        if proc.returncode != 0:
            detail = proc.stderr.strip().splitlines()[-1] if proc.stderr.strip() else "compiler failed"
            return False, src, f"FAIL {src.name}: {detail}"
        deps = _dep_list(obj)
        if deps is None:
            return False, src, f"FAIL {src.name}: compiler produced no dependency file"
        Path(str(obj) + ".cmd").write_text("\0".join(cmd), encoding="utf-8", newline="\n")
        Path(str(obj) + ".from").write_text(_made_from(deps), encoding="utf-8", newline="\n")
        return True, src, f"ok {src.name}"

    failed: list[str] = []
    with ThreadPoolExecutor(max_workers=min(8, len(jobs) or 1)) as pool:
        for ok, src, msg in pool.map(build_one, jobs):
            print("  ", msg)
            if not ok:
                failed.append(f"{src.name}: {msg}")
    if failed:
        raise SystemExit("compilation failed: " + "; ".join(failed))
    missing = [str(o) for o in objs if not o.exists()]
    if missing:
        raise SystemExit("object files missing: " + ", ".join(missing))
    return objs


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=str(OUT_DIR / "nativ.exe"))
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args()
    out = Path(args.out)
    tc = toolchain()

    if args.check:
        required = [FORK / "launcher/hub.cpp", FORK / "launcher/vitasync.cpp",
                    FORK / "launcher/nativ.manifest", FORK / "assets/brand/reclassified-app.ico",
                    FORK / "third_party/imgui/imgui.cpp", tc["sdl_dll"]]
        missing = [str(p) for p in required if not p.exists()]
        print("launcher inputs:", "OK" if not missing else f"MISSING {missing}")
        print("toolchain:", tc["cxx"])
        return 0 if not missing else 1

    OUT_DIR.mkdir(parents=True, exist_ok=True)
    out.parent.mkdir(parents=True, exist_ok=True)
    if out.name == "Launcher.exe":
        contract = runpy.run_path(str(WS / "tools/codrun/fsr-sdk/package_contract.py"))
        fsr_inputs = contract["sources"](out.name)
    sdl_inc = tc["sdl_include"]
    common_includes = ["-I", str(FORK / "runtime/ui"), "-I", str(FORK / "runtime/platform"),
                       "-I", str(FORK / "third_party/nativ-sync"),
                       "-I", str(FORK / "third_party/monocypher"),
                       "-I", str(sdl_inc)]
    cxxflags = ["-O2", "-std=c++17", "-w", "-I", str(FORK / "third_party/imgui"),
                "-I", str(FORK / "third_party/imgui/backends"), *common_includes]
    imflags = ["-D_FILE_OFFSET_BITS=64", "-include", str(FORK / "runtime/platform/win32_compat.h")]
    objs = compile_objects(tc, cxxflags, imflags)

    ico = FORK / "assets/brand/reclassified-app.ico"
    rc = OBJ_DIR / "nativ.rc"
    rc.write_text(f'1 ICON "{ico}"\n1 24 "{FORK / "launcher/nativ.manifest"}"\n', encoding="utf-8")
    res_obj = OBJ_DIR / "nativ_res.o"
    proc = run([tc["windres"], str(rc), "-O", "coff", "-o", str(res_obj)])
    if proc.returncode != 0:
        raise SystemExit("windres failed: " + proc.stderr[-500:])

    cxx = tc["cxx"]
    link = [cxx, *cxxflags, "-Wall", f'-DREPO_ROOT="{FORK.as_posix()}"',
            str(FORK / "launcher/hub.cpp"), str(FORK / "launcher/vitasync.cpp"), *[str(o) for o in objs],
            str(res_obj), str(tc["sdl_lib"]), "-mwindows", "-static", "-lpthread", "-lws2_32",
            "-lbcrypt", "-o", str(out)]
    proc = run(link, timeout=600)
    if proc.returncode != 0:
        print(proc.stdout[-1500:])
        print(proc.stderr[-4000:])
        return 1
    sdl_copy = out.parent / "SDL3.dll"
    if not sdl_copy.exists() or sdl_copy.read_bytes() != tc["sdl_dll"].read_bytes():
        tmp_dll = sdl_copy.with_name(sdl_copy.name + f".tmp{os.getpid()}")
        tmp_dll.write_bytes(tc["sdl_dll"].read_bytes())
        os.replace(tmp_dll, sdl_copy)
    h = hashlib.sha256(out.read_bytes()).hexdigest()
    if out.name == "Launcher.exe":
        contract["stamp"](out, fsr_inputs)
    print(f"built {out} ({out.stat().st_size} B, sha256 {h[:16]}…), SDL3.dll beside {out.parent}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
