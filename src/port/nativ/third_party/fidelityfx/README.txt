# AMD FidelityFX temporal upscalers

The renderer includes two analytical upscalers from the MIT-licensed [FidelityFX SDK 2.4.0 sources](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/tree/7539ae8b6568ad29ed78a753404351daf3b5cca7/Kits/FidelityFX/upscalers/fsr3). The game selects the component version independently of the SDK tag.

| Component | AMD declarations | Local shaders | SDL_GPU host |
| --- | --- | --- | --- |
| 3.1.6 | [ffx_fsr3upscaler.h](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/blob/7539ae8b6568ad29ed78a753404351daf3b5cca7/Kits/FidelityFX/upscalers/fsr3/include/ffx_fsr3upscaler.h) | `gpu/fsr3upscaler` | `runtime/gfx/fsr/fsr.c` |
| 2.3.4 | [ffx_fsr2.h](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/blob/7539ae8b6568ad29ed78a753404351daf3b5cca7/Kits/FidelityFX/upscalers/fsr3/include/ffx_fsr2.h) | `gpu/fsr2` | `runtime/gfx/fsr2/fsr2.inc` |

The common analytical headers use [the newer notice](LICENSE-2026.txt). The [earlier GLSL sources](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/tree/c6efa6bf7f2027b3ec94f28578bb5965eabb9e55/sdk/include/FidelityFX/gpu) supplied shared support headers, callback references and GLSL entry points, covered by [the earlier notice](LICENSE.txt). The local wrappers use combined samplers, explicit image formats, two atomic storage buffers and bounded shader accesses. The RCAS include resolves to the local core. The 2.3.4 luminance pyramid stores just the two levels the algorithm consumes. The active area is distinct from the pitch of the guest surface. Alpha is preserved for subsequent composition.

Regenerate the embedded shader headers from the workspace root with a local glslang executable.

```powershell
python -I port/nativ/runtime/gfx/fsr/build_spirv.py x/tools/glslang/bin/glslang.exe
python -I port/nativ/runtime/gfx/fsr2/build_spirv.py x/tools/glslang/bin/glslang.exe
```

Both run directly through the project's compute pipeline. Neither requires an external AMD runtime. They do temporal reconstruction, with no interpolation of extra frames.
