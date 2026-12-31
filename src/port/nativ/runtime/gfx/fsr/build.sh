#!/bin/bash
# build.sh: regenerate the embedded FSR 3.1.6 shaders through the single Python generator
# (build_spirv.py also runs passes.py and aliases duplicate SPIR-V payloads).
set -e
D=$(cd "$(dirname "$0")" && pwd); OUT=$D/../fsr_shaders.h
python3 "$D/build_spirv.py" "$(command -v glslangValidator)" "$(command -v spirv-opt)" "$OUT"
