#version 450
#extension GL_GOOGLE_include_directive : require
#include "view_common.glsl"
layout(set = 2, binding = 0) uniform sampler2D src;   // a depth texture: its depth in .r
// view_msl's main0_view_depth: X8U24 (24-bit depth, as the software path stores and reads it); mode 1, D16 read as U16: 16-bit
void main() {
	uint sub; uvec2 sp = srcpix(uvec2(gl_FragCoord.xy), sub);
	uint mask = u.swz.x;
	sp = (sp & ~mask) + (mask >> 1u);
	float d = texelFetch(src, ivec2(sp), 0).r;
	if (u.mode == 1u) { float qd = floor(d * 65535.0 + 0.5) / 65535.0; o = vec4(qd, qd, qd, 1.0); return; }
	// INSTR-38: recover the raw 24-bit lattice value p exactly, then divide once. The shipped `floor(d*m + 0.5)` overshoots
	// every odd raw value in [2^23, 2^24) by one step (d*m+0.5 ties round-to-even; tools/instr38/quant_check.py: 25% of the
	// lattice, and the recovery is exact under both host decode models). The D16 branch above keeps the shipped arithmetic.
	float m = 16777215.0; float t = d * m; float r = fma(d, m, -t);
	float p = t + (r > 0.5 ? 1.0 : (r < -0.5 ? -1.0 : 0.0)); float qd = p / m;
	o = vec4(qd, qd, qd, 1.0);
}
