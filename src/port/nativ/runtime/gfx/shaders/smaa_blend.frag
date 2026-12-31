#version 450
#extension GL_GOOGLE_include_directive : require
#include "smaa_post.glsl"
// post.c's smaa_blend_fs: SMAA pass 3 of 3, neighborhood blending. The extra sampler is the
// weights texture the second pass wrote (t1).
layout(set = 2, binding = 1) uniform sampler2D t1;
// The original's SMAANeighborhoodBlendingVS offset, folded into the fragment.
void main() {
	vec2 uv = (gl_FragCoord.xy - u.origin) * u.rcp;
	vec4 offset = mad(SMAA_RT_METRICS.xyxy, vec4(1.0, 0.0, 0.0, 1.0), uv.xyxy);
	o = smaa_neighborhood_blending(t, t1, uv, offset);
}
