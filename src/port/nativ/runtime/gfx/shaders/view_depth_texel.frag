#version 450
// Restricted path for the exact scaled source texel. The host checks both
// pitches, both strides, offset, MSAA, mask, extents and mode.
layout(set = 2, binding = 0) uniform sampler2D src;
layout(set = 3, binding = 0, std140) uniform ViewU {
    uint off_bytes, tex_stride, tgt_stride, tex_bpp, tgt_bpp, mode, tgt_w, tgt_h;
    uvec4 swz;
    uint scale, scale_y, ms_x, ms_y;
} u;
layout(location = 0) out vec4 o;
void main() {
    float d = texelFetch(src, ivec2(gl_FragCoord.xy), 0).r;
    if (u.mode == 1u) {
        float qd = floor(d * 65535.0 + 0.5) / 65535.0;
        o = vec4(qd, qd, qd, 1.0);
        return;
    }
    float m = 16777215.0;
    float t = d * m;
    float r = fma(d, m, -t);
    float p = t + (r > 0.5 ? 1.0 : (r < -0.5 ? -1.0 : 0.0));
    float qd = p / m;
    o = vec4(qd, qd, qd, 1.0);
}
