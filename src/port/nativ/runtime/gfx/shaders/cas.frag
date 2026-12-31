#version 450
#extension GL_GOOGLE_include_directive : require
#include "post_common.glsl"
// post.c's cas_fs (AMD FidelityFX CAS, the published algorithm): the same steps
void main() {
	vec2 r = u.rcp, uv = (gl_FragCoord.xy - u.origin) * r;
	vec3 color = tap(uv);
	if (u.k.x > 0.0) {
		vec3 a = tap(uv + vec2(-r.x, -r.y)), b = tap(uv + vec2(0.0, -r.y)), c = tap(uv + vec2(r.x, -r.y));
		vec3 d = tap(uv + vec2(-r.x, 0.0)), f = tap(uv + vec2(r.x, 0.0));
		vec3 g = tap(uv + vec2(-r.x, r.y)), h = tap(uv + vec2(0.0, r.y)), i = tap(uv + vec2(r.x, r.y));
		vec3 mn = min(min(min(d, color), min(f, b)), h), mx = max(max(max(d, color), max(f, b)), h);
		mn += min(mn, min(min(a, c), min(g, i))); mx += max(mx, max(max(a, c), max(g, i)));
		vec3 amp = sqrt(clamp(min(mn, 2.0 - mx) / max(mx, vec3(1e-5)), 0.0, 1.0));
		vec3 w = amp * (-1.0 / mix(8.0, 5.0, clamp(u.k.x, 0.0, 1.0)));
		color = clamp((b * w + d * w + f * w + h * w + color) / (1.0 + 4.0 * w), 0.0, 1.0);
	}
	color = clamp(max(color * u.k.y + u.k.z, color * u.k.w), 0.0, 1.0);
	if (u.grade.w > 0.0) {
		color = clamp((color - 0.5) * u.grade.y + 0.5, 0.0, 1.0);
		color *= u.grade.x;
		color = pow(clamp(color, 0.0, 1.0), vec3(u.grade.z));
		vec3 inv = vec3(1.0) - color;
        color = clamp(color + u.tones.x * color * inv * inv * inv + u.tones.y * color * color * color * inv, 0.0, 1.0);
        color = clamp(color * u.color.rgb, 0.0, 1.0);
        color = mix(vec3(dot(color,vec3(0.213,0.715,0.072))), color, u.color.w);
	}
	o = vec4(color, 1.0);
}
