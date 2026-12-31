// post.c's PostU (k: pass parameter, RGB gain, RGB offset, shadow slope) and helpers
layout(set = 2, binding = 0) uniform sampler2D t;
layout(set = 3, binding = 0, std140) uniform PostU { vec2 rcp; vec2 origin; vec4 k; vec4 grade; vec4 color; vec4 tones; } u;
layout(location = 0) out vec4 o;
float lum(vec3 c) { return dot(c, vec3(0.299, 0.587, 0.114)); }
vec3 tap(vec2 uv) { return textureLod(t, uv, 0.0).rgb; }
