#version 450
#extension GL_GOOGLE_include_directive : require
#include "smaa_post.glsl"
// post.c's smaa_edge_fs: SMAA pass 1 of 3, luma edge detection. The original's
// SMAAEdgeDetectionVS offsets, folded into the fragment (uv varies linearly). The edges go out
// in rg; the target is cleared to zero first (the pass discards non-edge pixels).
void main() {
	vec2 uv = (gl_FragCoord.xy - u.origin) * u.rcp;
	vec4 offset[3];
	offset[0] = mad(SMAA_RT_METRICS.xyxy, vec4(-1.0, 0.0, 0.0, -1.0), uv.xyxy);
	offset[1] = mad(SMAA_RT_METRICS.xyxy, vec4( 1.0, 0.0, 0.0,  1.0), uv.xyxy);
	offset[2] = mad(SMAA_RT_METRICS.xyxy, vec4(-2.0, 0.0, 0.0, -2.0), uv.xyxy);
	vec2 edges = smaa_luma_edge_detection(t, uv, offset);
	o = vec4(edges, 0.0, 0.0);
}
