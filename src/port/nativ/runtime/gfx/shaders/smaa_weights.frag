#version 450
#extension GL_GOOGLE_include_directive : require
#include "smaa_post.glsl"
// post.c's smaa_weights_fs: SMAA pass 2 of 3, blending weight calculation. The extra samplers
// are the two lookup tables (smaa_luts.h): t1 = area (160x560 RG8), t2 = search (64x16 R8).
layout(set = 2, binding = 1) uniform sampler2D t1;
layout(set = 2, binding = 2) uniform sampler2D t2;
// The original's SMAABlendingWeightCalculationVS offsets and pixcoord, folded into the fragment.
void main() {
	vec2 uv = (gl_FragCoord.xy - u.origin) * u.rcp;
	vec2 pixcoord = uv * SMAA_RT_METRICS.zw;
	vec4 offset[3];
	offset[0] = mad(SMAA_RT_METRICS.xyxy, vec4(-0.25, -0.125, 1.25, -0.125), uv.xyxy);
	offset[1] = mad(SMAA_RT_METRICS.xyxy, vec4(-0.125, -0.25, -0.125, 1.25), uv.xyxy);
	offset[2] = mad(SMAA_RT_METRICS.xxyy, vec4(-2.0, 2.0, -2.0, 2.0) * float(SMAA_MAX_SEARCH_STEPS), vec4(offset[0].xz, offset[1].yw));
	o = smaa_blending_weight_calculation(t, t1, t2, uv, pixcoord, offset, vec4(0.0)); // subsample indices are zero for SMAA 1x
}
