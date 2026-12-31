#version 450
// Packed U8 words in R,G. The CPU proves offset zero, equal row bytes, bounds,
// no MSAA, identity swizzle, intact words and scale at least one.
layout(set = 2, binding = 0) uniform sampler2D src;
layout(set = 3, binding = 0, std140) uniform ViewU {
    uint off_bytes, tex_stride, tgt_stride, tex_bpp, tgt_bpp, mode, tgt_w, tgt_h;
    uvec4 swz;
    uint scale, scale_y, ms_x, ms_y;
} u;
layout(location = 0) out vec4 o;
void main() {
    uvec2 p = uvec2(gl_FragCoord.xy);
    uint word = p.x / u.scale;
    // Equivalent to (word >> 1) * scale + p.x % scale. No change to subpixel phase.
    p.x -= ((word + 1u) >> 1u) * u.scale;
    uvec2 both = floatBitsToUint(texelFetch(src, ivec2(p), 0).rg);
    uint raw = (word & 1u) == 0u ? both.x : both.y;
    uvec4 bytes = (uvec4(raw) >> uvec4(0u, 8u, 16u, 24u)) & uvec4(255u);
    o = vec4(bytes) / 255.0;
}
