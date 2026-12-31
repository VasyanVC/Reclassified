#version 450
// Identity mode-0 texel read: target_view verified off=0, equal pitch/bpp,
// identity swizzle and the shader fast-path bounds for every destination texel.
layout(set = 2, binding = 0) uniform sampler2D src;
layout(location = 0) out vec4 o;
void main() {
    o = texelFetch(src, ivec2(gl_FragCoord.xy), 0);
}
