/*
 * Present-time post-processing on the finished frame (window.c's present loop): the frame's AA --
 * SMAA 1x (RECOMP_SMAA) or FXAA 3.11 (the quality variant), in whichever slot the resolution
 * asks for -- then AMD's Contrast Adaptive Sharpening at the window's output resolution, after
 * the downscale, to give back the crispness a supersampled image loses on the way down.
 *
 *   settings "post_aa"  0 | 1 (default 1)    the AA pass   (PCSB00232 always uses the calibrated quality pass)
 *   settings "sharpen"  0..1  (default 0.35) CAS strength  (RECOMP_SHARPEN wins; 0 = off; the value
 *                                                          paired with SMAA is 0.40 -- campaign board 2026-12-10)
 *   env      RECOMP_SMAA  1 = SMAA instead of FXAA (default OFF; on any setup failure the run
 *                         falls back to FXAA -- the AA never disappears)
 *
 * SMAA runs exactly where FXAA would: on the output grid after the downscale when the frame is
 * supersampled past the window (output_aa -- the edge search then sees the image the window
 * actually displays), otherwise at the frame's own resolution -- before any downsampling, so its
 * edge search sees the real pixels.
 *
 * The shaders are Metal Shading Language here, with SPIR-V twins for Vulkan (runtime/gfx/shaders/post.vert,
 * fxaa.frag, cas.frag, smaa_edge.frag, smaa_weights.frag, smaa_blend.frag, compiled into vk_shaders.h by
 * vk/build.sh; a change to one side is made to the other). The FXAA/CAS passes are written from the published
 * algorithms (Lottes' FXAA 3.11, AMD FidelityFX CAS), not copied code. The SMAA passes are ported from the
 * SMAA reference implementation (SMAA.hlsl, Copyright (C) 2013 Jorge Jimenez, Jose I. Echevarria, Belen Masia,
 * Fernando Navarro, Diego Gutierrez) under its MIT-style permission notice, which travels with the primary
 * port (runtime/gfx/shaders/smaa_post.glsl) and with the precomputed lookup tables (smaa_luts.h).
 */
#include <SDL3/SDL.h>
#include "gfx.h"
#include "vk_shaders.h"   /* the post shaders' SPIR-V twins, for Vulkan */
#include "smaa_luts.h"    /* SMAA's precomputed area/search tables, for RECOMP_SMAA (both shader formats) */
#include "caps.h"         /* INSTR-31 phase 2: the tier's post-processing defaults */
#include "../ui/codbod_display_options.h"
#include "settings.h"
#include "codbod_cas_probe.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static const char post_msl[] =
	"#include <metal_stdlib>\n"
	"using namespace metal;\n"
	"struct VOut { float4 pos [[position]]; };\n"
	"vertex VOut post_vs(uint vid [[vertex_id]]) { float2 p = float2((vid << 1) & 2, vid & 2); VOut o; o.pos = float4(p * 2.0 - 1.0, 0.0, 1.0); return o; }\n"
	"struct PostU { float2 rcp; float2 origin; float4 k; float4 grade; float4 color; float4 tones; };\n"
	"static float lum(float3 c) { return dot(c, float3(0.299, 0.587, 0.114)); }\n"
	"static float3 tap(texture2d<float> t, sampler s, float2 uv) { return t.sample(s, uv, level(0.0)).rgb; }\n"
	/* FXAA 3.11 quality: local contrast test, edge direction, a walk along the edge in both directions to
	 * its ends, then a blend across the edge by how far this pixel is from the nearer end (and a subpixel
	 * term for single-pixel features) */
	"fragment float4 fxaa_fs(VOut in [[stage_in]], texture2d<float> t [[texture(0)]], sampler s [[sampler(0)]], constant PostU &u [[buffer(0)]]) {\n"
	"  float2 r = u.rcp, uv = (in.pos.xy - u.origin) * r;\n"
	"  float3 cM = tap(t, s, uv); float lM = lum(cM);\n"
	"  float lN = lum(tap(t, s, uv + float2(0.0, -r.y))), lS = lum(tap(t, s, uv + float2(0.0, r.y)));\n"
	"  float lE = lum(tap(t, s, uv + float2(r.x, 0.0))), lW = lum(tap(t, s, uv + float2(-r.x, 0.0)));\n"
	"  float lMin = min(lM, min(min(lN, lS), min(lE, lW))), lMax = max(lM, max(max(lN, lS), max(lE, lW))), range = lMax - lMin;\n"
	"  bool gentle_threshold = u.k.x > 0.0;\n"
	"  float threshold = gentle_threshold ? max(0.0216, lMax * 0.105) : max(0.0312, lMax * 0.125);\n"
	"  if (range < threshold * (gentle_threshold ? 0.75 : 1.0)) return float4(cM, 1.0);\n"
	"  float lNW = lum(tap(t, s, uv + float2(-r.x, -r.y))), lNE = lum(tap(t, s, uv + float2(r.x, -r.y)));\n"
	"  float lSW = lum(tap(t, s, uv + float2(-r.x, r.y))), lSE = lum(tap(t, s, uv + float2(r.x, r.y)));\n"
	"  float lNS = lN + lS, lWE = lW + lE;\n"
	"  float eH = abs(-2.0 * lW + lNW + lSW) + abs(-2.0 * lM + lNS) * 2.0 + abs(-2.0 * lE + lNE + lSE);\n"
	"  float eV = abs(-2.0 * lN + lNW + lNE) + abs(-2.0 * lM + lWE) * 2.0 + abs(-2.0 * lS + lSW + lSE);\n"
	"  bool horz = eH >= eV;\n"
	"  float l1 = horz ? lN : lW, l2 = horz ? lS : lE, g1 = l1 - lM, g2 = l2 - lM;\n"
	"  bool steep1 = abs(g1) >= abs(g2); float gS = 0.25 * max(abs(g1), abs(g2));\n"
	"  float stepL = horz ? r.y : r.x, lAvg;\n"
	"  if (steep1) { stepL = -stepL; lAvg = 0.5 * (l1 + lM); } else lAvg = 0.5 * (l2 + lM);\n"
	"  float2 cuv = uv; if (horz) cuv.y += stepL * 0.5; else cuv.x += stepL * 0.5;\n"
	"  float2 off = horz ? float2(r.x, 0.0) : float2(0.0, r.y), uv1 = cuv - off, uv2 = cuv + off;\n"
	"  float e1 = lum(tap(t, s, uv1)) - lAvg, e2 = lum(tap(t, s, uv2)) - lAvg;\n"
	"  bool r1 = abs(e1) >= gS, r2 = abs(e2) >= gS;\n"
	"  const float Q[12] = { 1.0, 1.0, 1.0, 1.0, 1.0, 1.5, 2.0, 2.0, 2.0, 2.0, 4.0, 8.0 };\n"
	"  if (!r1) uv1 -= off; if (!r2) uv2 += off;\n"
	"  for (int i = 2; i < 12 && !(r1 && r2); i++) {\n"
	"    if (!r1) { e1 = lum(tap(t, s, uv1)) - lAvg; r1 = abs(e1) >= gS; if (!r1) uv1 -= off * Q[i]; }\n"
	"    if (!r2) { e2 = lum(tap(t, s, uv2)) - lAvg; r2 = abs(e2) >= gS; if (!r2) uv2 += off * Q[i]; }\n"
	"  }\n"
	"  float d1 = horz ? uv.x - uv1.x : uv.y - uv1.y, d2 = horz ? uv2.x - uv.x : uv2.y - uv.y;\n"
	"  bool dir1 = d1 < d2; float dF = min(d1, d2), thick = max(d1 + d2, 1e-6);\n"
	"  float pOff = -dF / thick + 0.5;\n"
	"  bool smaller = lM < lAvg, right = ((dir1 ? e1 : e2) < 0.0) != smaller;\n"
	"  float fOff = right ? pOff : 0.0;\n"
	"  float lAll = (1.0 / 12.0) * (2.0 * (lNS + lWE) + lNW + lNE + lSW + lSE);\n"
	"  float sp = clamp(abs(lAll - lM) / range, 0.0, 1.0); sp = (-2.0 * sp + 3.0) * sp * sp;\n"
	"  fOff = max(fOff, sp * sp * 0.75);\n"
	"  if (gentle_threshold) fOff *= smoothstep(threshold * 0.75, threshold * 1.35, range);\n"
	"  float2 fuv = uv; if (horz) fuv.y += fOff * stepL; else fuv.x += fOff * stepL;\n"
	"  return float4(tap(t, s, fuv), 1.0);\n"
	"}\n"
	/* CAS: each pixel pulled away from its 4 neighbours by a weight that shrinks where the local 3x3 range
	 * is already high (no ringing on hard edges) */
	"fragment float4 cas_fs(VOut in [[stage_in]], texture2d<float> t [[texture(0)]], sampler s [[sampler(0)]], constant PostU &u [[buffer(0)]]) {\n"
	"  float2 r = u.rcp, uv = (in.pos.xy - u.origin) * r;\n"
	"  float3 color = tap(t, s, uv);\n"
	"  if (u.k.x > 0.0) {\n"
	"    float3 a = tap(t, s, uv + float2(-r.x, -r.y)), b = tap(t, s, uv + float2(0.0, -r.y)), c = tap(t, s, uv + float2(r.x, -r.y));\n"
	"    float3 d = tap(t, s, uv + float2(-r.x, 0.0)), f = tap(t, s, uv + float2(r.x, 0.0));\n"
	"    float3 g = tap(t, s, uv + float2(-r.x, r.y)), h = tap(t, s, uv + float2(0.0, r.y)), i = tap(t, s, uv + float2(r.x, r.y));\n"
	"    float3 mn = min(min(min(d, color), min(f, b)), h), mx = max(max(max(d, color), max(f, b)), h);\n"
	"    mn += min(mn, min(min(a, c), min(g, i))); mx += max(mx, max(max(a, c), max(g, i)));\n"
	"    float3 amp = sqrt(clamp(min(mn, 2.0 - mx) / max(mx, float3(1e-5)), 0.0, 1.0));\n"
	"    float3 w = amp * (-1.0 / mix(8.0, 5.0, clamp(u.k.x, 0.0, 1.0)));\n"
	"    color = clamp((b * w + d * w + f * w + h * w + color) / (1.0 + 4.0 * w), 0.0, 1.0);\n"
	"  }\n"
	"  color = clamp(max(color * u.k.y + u.k.z, color * u.k.w), 0.0, 1.0);\n"
	"  if (u.grade.w > 0.0) {\n"
	"    color = clamp((color - 0.5) * u.grade.y + 0.5, 0.0, 1.0);\n"
	"    color *= u.grade.x;\n"
	"    color = powr(clamp(color, 0.0, 1.0), float3(u.grade.z));\n"
	"    float3 inv = float3(1.0) - color;\n"
	"    color = clamp(color + u.tones.x * color * inv * inv * inv + u.tones.y * color * color * color * inv, 0.0, 1.0);\n"
	"    color = clamp(color * u.color.rgb, 0.0, 1.0);\n"
	"    color = mix(float3(dot(color,float3(0.213,0.715,0.072))), color, u.color.w);\n"
	"  }\n"
	"  return float4(color, 1.0);\n"
	"}\n"
	/* SMAA 1x (edge detection, blending weight calculation, neighborhood blending): the MSL twins of
	 * smaa_edge.frag / smaa_weights.frag / smaa_blend.frag, ported from the SMAA reference implementation
	 * (SMAA.hlsl, Copyright (C) 2013 Jorge Jimenez, Jose I. Echevarria, Belen Masia, Fernando Navarro,
	 * Diego Gutierrez; the MIT-style permission notice travels with the primary port,
	 * runtime/gfx/shaders/smaa_post.glsl). The original computes the per-pixel offsets in its vertex
	 * shaders; folded into the fragments here (uv varies linearly, the values are identical), with
	 * PostU.k carrying SMAA_RT_METRICS = (1/w, 1/h, w, h). round(x) is floor(x + 0.5): the same value as
	 * GLSL's round() on the x >= 0 domain this shader stays in. SMAA_PRESET_HIGH constants (threshold
	 * 0.1, 16 search steps, 8 diagonal, 25% corner rounding) match smaa_post.glsl. */
	"static float2 smaa_round(float2 v) { return floor(v + 0.5); }\n"
	"static float4 smaa_round(float4 v) { return floor(v + 0.5); }\n"
	"static void smaa_movc(bool2 c, thread float2 &v, float2 x) { if (c.x) v.x = x.x; if (c.y) v.y = x.y; }\n"
	"static float2 smaa_luma_edge_detection(texture2d<float> colorTex, sampler cs, float2 texcoord, thread float4 (&offset)[3], constant PostU &u) {\n"
	"  float3 weights = float3(0.2126, 0.7152, 0.0722);\n"
	"  float L = dot(colorTex.sample(cs, texcoord).rgb, weights);\n"
	"  float Lleft = dot(colorTex.sample(cs, offset[0].xy).rgb, weights), Ltop = dot(colorTex.sample(cs, offset[0].zw).rgb, weights);\n"
	"  float4 delta; delta.xy = abs(L - float2(Lleft, Ltop));\n"
	"  float2 edges = step(float2(u.grade.x), delta.xy);\n"
	"  if (dot(edges, float2(1.0, 1.0)) == 0.0) { discard_fragment(); return edges; }\n"
	"  float Lright = dot(colorTex.sample(cs, offset[1].xy).rgb, weights), Lbottom = dot(colorTex.sample(cs, offset[1].zw).rgb, weights);\n"
	"  delta.zw = abs(L - float2(Lright, Lbottom));\n"
	"  float2 maxDelta = max(delta.xy, delta.zw);\n"
	"  float Lleftleft = dot(colorTex.sample(cs, offset[2].xy).rgb, weights), Ltoptop = dot(colorTex.sample(cs, offset[2].zw).rgb, weights);\n"
	"  delta.zw = abs(float2(Lleft, Ltop) - float2(Lleftleft, Ltoptop));\n"
	"  maxDelta = max(maxDelta.xy, delta.zw);\n"
	"  float finalDelta = max(maxDelta.x, maxDelta.y);\n"
	"  edges *= step(float2(finalDelta), 2.0 * delta.xy);\n"
	"  return edges;\n"
	"}\n"
	"static float2 smaa_decode_diag(float2 e) { e.r = e.r * abs(5.0 * e.r - 5.0 * 0.75); return smaa_round(e); }\n"
	"static float4 smaa_decode_diag4(float4 e) { e.rb = e.rb * abs(5.0 * e.rb - 5.0 * 0.75); return smaa_round(e); }\n"
	"static float2 smaa_search_diag1(texture2d<float> edgesTex, sampler es, float2 texcoord, float2 dir, thread float2 &e, constant PostU &u) {\n"
	"  float4 coord = float4(texcoord, -1.0, 1.0);\n"
	"  float3 t = float3(u.k.xy, 1.0);\n"
	"  while (coord.z < u.grade.z - 1.0 && coord.w > 0.9) { coord.xyz = mad(t, float3(dir, 1.0), coord.xyz); e = edgesTex.sample(es, coord.xy, level(0.0)).rg; coord.w = dot(e, float2(0.5, 0.5)); }\n"
	"  return coord.zw;\n"
	"}\n"
	"static float2 smaa_search_diag2(texture2d<float> edgesTex, sampler es, float2 texcoord, float2 dir, thread float2 &e, constant PostU &u) {\n"
	"  float4 coord = float4(texcoord, -1.0, 1.0); coord.x += 0.25 * u.k.x;\n" /* @SearchDiag2Optimization */
	"  float3 t = float3(u.k.xy, 1.0);\n"
	"  while (coord.z < u.grade.z - 1.0 && coord.w > 0.9) { coord.xyz = mad(t, float3(dir, 1.0), coord.xyz); e = smaa_decode_diag(edgesTex.sample(es, coord.xy, level(0.0)).rg); coord.w = dot(e, float2(0.5, 0.5)); }\n"
	"  return coord.zw;\n"
	"}\n"
	"static float2 smaa_area_diag(texture2d<float> areaTex, sampler sa, float2 dist, float2 e, float offset) {\n"
	"  float2 texcoord = float2(20.0, 20.0) * e + dist;\n" /* SMAA_AREATEX_MAX_DISTANCE_DIAG */
	"  texcoord = (1.0 / float2(160.0, 560.0)) * texcoord + 0.5 * (1.0 / float2(160.0, 560.0));\n"
	"  texcoord.x += 0.5;\n" /* diagonal areas are on the second half of the texture */
	"  texcoord.y += (1.0 / 7.0) * offset;\n"
	"  return areaTex.sample(sa, texcoord, level(0.0)).rg;\n"
	"}\n"
	"static float2 smaa_calculate_diag_weights(texture2d<float> edgesTex, sampler es, texture2d<float> areaTex, sampler sa, float2 texcoord, float2 e, constant PostU &u) {\n"
	"  float2 weights = float2(0.0, 0.0);\n"
	"  float4 d; float2 end;\n"
	"  if (e.r > 0.0) { d.xz = smaa_search_diag1(edgesTex, es, texcoord, float2(-1.0, 1.0), end, u); d.x += float(end.y > 0.9); } else d.xz = float2(0.0, 0.0);\n"
	"  d.yw = smaa_search_diag1(edgesTex, es, texcoord, float2(1.0, -1.0), end, u);\n"
	"  if (d.x + d.y > 2.0) {\n"
	"    float4 coords = mad(float4(-d.x + 0.25, d.x, d.y, -d.y - 0.25), u.k.xyxy, texcoord.xyxy);\n"
	"    float4 c;\n"
	"    c.xy = edgesTex.sample(es, coords.xy, level(0.0), int2(-1, 0)).rg;\n"
	"    c.zw = edgesTex.sample(es, coords.zw, level(0.0), int2(1, 0)).rg;\n"
	"    c.yxwz = smaa_decode_diag4(c.xyzw);\n"
	"    float2 cc = mad(float2(2.0, 2.0), c.xz, c.yw);\n"
	"    smaa_movc(d.zw >= float2(0.9), cc, float2(0.0, 0.0));\n"
	"    weights += smaa_area_diag(areaTex, sa, d.xy, cc, 0.0);\n"
	"  }\n"
	"  d.xz = smaa_search_diag2(edgesTex, es, texcoord, float2(-1.0, -1.0), end, u);\n"
	"  if (edgesTex.sample(es, texcoord, level(0.0), int2(1, 0)).r > 0.0) { d.yw = smaa_search_diag2(edgesTex, es, texcoord, float2(1.0, 1.0), end, u); d.y += float(end.y > 0.9); } else d.yw = float2(0.0, 0.0);\n"
	"  if (d.x + d.y > 2.0) {\n"
	"    float4 coords = mad(float4(-d.x, -d.x, d.y, d.y), u.k.xyxy, texcoord.xyxy);\n"
	"    float4 c;\n"
	"    c.x = edgesTex.sample(es, coords.xy, level(0.0), int2(-1, 0)).g;\n"
	"    c.y = edgesTex.sample(es, coords.xy, level(0.0), int2(0, -1)).r;\n"
	"    c.zw = edgesTex.sample(es, coords.zw, level(0.0), int2(1, 0)).gr;\n"
	"    float2 cc = mad(float2(2.0, 2.0), c.xz, c.yw);\n"
	"    smaa_movc(d.zw >= float2(0.9), cc, float2(0.0, 0.0));\n"
	"    weights += smaa_area_diag(areaTex, sa, d.xy, cc, 0.0).gr;\n"
	"  }\n"
	"  return weights;\n"
	"}\n"
	"static float smaa_search_length(texture2d<float> searchTex, sampler ss, float2 e, float offset) {\n"
	"  float2 scale = float2(66.0, 33.0) * float2(0.5, -1.0), bias = float2(66.0 * offset, 33.0);\n"
	"  scale += float2(-1.0, 1.0); bias += float2(0.5, -0.5);\n"
	"  scale *= 1.0 / float2(64.0, 16.0); bias *= 1.0 / float2(64.0, 16.0);\n"
	"  return searchTex.sample(ss, mad(scale, e, bias), level(0.0)).r;\n"
	"}\n"
	"static float smaa_search_x_left(texture2d<float> edgesTex, sampler es, texture2d<float> searchTex, sampler ss, float2 texcoord, float end, constant PostU &u) {\n"
	"  float2 e = float2(0.0, 1.0);\n"
	"  while (texcoord.x > end && e.g > 0.8281 && e.r == 0.0) { e = edgesTex.sample(es, texcoord, level(0.0)).rg; texcoord = mad(-float2(2.0, 0.0), u.k.xy, texcoord); }\n"
	"  float offset = mad(-(255.0 / 127.0), smaa_search_length(searchTex, ss, e, 0.0), 3.25);\n"
	"  return mad(u.k.x, offset, texcoord.x);\n"
	"}\n"
	"static float smaa_search_x_right(texture2d<float> edgesTex, sampler es, texture2d<float> searchTex, sampler ss, float2 texcoord, float end, constant PostU &u) {\n"
	"  float2 e = float2(0.0, 1.0);\n"
	"  while (texcoord.x < end && e.g > 0.8281 && e.r == 0.0) { e = edgesTex.sample(es, texcoord, level(0.0)).rg; texcoord = mad(float2(2.0, 0.0), u.k.xy, texcoord); }\n"
	"  float offset = mad(-(255.0 / 127.0), smaa_search_length(searchTex, ss, e, 0.5), 3.25);\n"
	"  return mad(-u.k.x, offset, texcoord.x);\n"
	"}\n"
	"static float smaa_search_y_up(texture2d<float> edgesTex, sampler es, texture2d<float> searchTex, sampler ss, float2 texcoord, float end, constant PostU &u) {\n"
	"  float2 e = float2(1.0, 0.0);\n"
	"  while (texcoord.y > end && e.r > 0.8281 && e.g == 0.0) { e = edgesTex.sample(es, texcoord, level(0.0)).rg; texcoord = mad(-float2(0.0, 2.0), u.k.xy, texcoord); }\n"
	"  float offset = mad(-(255.0 / 127.0), smaa_search_length(searchTex, ss, e.gr, 0.0), 3.25);\n"
	"  return mad(u.k.y, offset, texcoord.y);\n"
	"}\n"
	"static float smaa_search_y_down(texture2d<float> edgesTex, sampler es, texture2d<float> searchTex, sampler ss, float2 texcoord, float end, constant PostU &u) {\n"
	"  float2 e = float2(1.0, 0.0);\n"
	"  while (texcoord.y < end && e.r > 0.8281 && e.g == 0.0) { e = edgesTex.sample(es, texcoord, level(0.0)).rg; texcoord = mad(float2(0.0, 2.0), u.k.xy, texcoord); }\n"
	"  float offset = mad(-(255.0 / 127.0), smaa_search_length(searchTex, ss, e.gr, 0.5), 3.25);\n"
	"  return mad(-u.k.y, offset, texcoord.y);\n"
	"}\n"
	"static float2 smaa_area(texture2d<float> areaTex, sampler sa, float2 dist, float e1, float e2, float offset) {\n"
	"  float2 texcoord = float2(16.0, 16.0) * smaa_round(4.0 * float2(e1, e2)) + dist;\n" /* rounding prevents precision errors of bilinear filtering */
	"  texcoord = (1.0 / float2(160.0, 560.0)) * texcoord + 0.5 * (1.0 / float2(160.0, 560.0));\n"
	"  texcoord.y = mad(1.0 / 7.0, offset, texcoord.y);\n"
	"  return areaTex.sample(sa, texcoord, level(0.0)).rg;\n"
	"}\n"
	"static void smaa_horizontal_corners(texture2d<float> edgesTex, sampler es, thread float2 &weights, float4 texcoord, float2 d) {\n"
	"  float2 leftRight = step(d.xy, d.yx);\n"
	"  float2 rounding = (1.0 - 0.25) * leftRight;\n" /* SMAA_CORNER_ROUNDING_NORM */
	"  rounding /= leftRight.x + leftRight.y;\n" /* reduce blending for pixels in the center of a line */
	"  float2 factor = float2(1.0, 1.0);\n"
	"  factor.x -= rounding.x * edgesTex.sample(es, texcoord.xy, level(0.0), int2(0, 1)).r;\n"
	"  factor.x -= rounding.y * edgesTex.sample(es, texcoord.zw, level(0.0), int2(1, 1)).r;\n"
	"  factor.y -= rounding.x * edgesTex.sample(es, texcoord.xy, level(0.0), int2(0, -2)).r;\n"
	"  factor.y -= rounding.y * edgesTex.sample(es, texcoord.zw, level(0.0), int2(1, -2)).r;\n"
	"  weights *= saturate(factor);\n"
	"}\n"
	"static void smaa_vertical_corners(texture2d<float> edgesTex, sampler es, thread float2 &weights, float4 texcoord, float2 d) {\n"
	"  float2 leftRight = step(d.xy, d.yx);\n"
	"  float2 rounding = (1.0 - 0.25) * leftRight;\n"
	"  rounding /= leftRight.x + leftRight.y;\n"
	"  float2 factor = float2(1.0, 1.0);\n"
	"  factor.x -= rounding.x * edgesTex.sample(es, texcoord.xy, level(0.0), int2(1, 0)).g;\n"
	"  factor.x -= rounding.y * edgesTex.sample(es, texcoord.zw, level(0.0), int2(1, 1)).g;\n"
	"  factor.y -= rounding.x * edgesTex.sample(es, texcoord.xy, level(0.0), int2(-2, 0)).g;\n"
	"  factor.y -= rounding.y * edgesTex.sample(es, texcoord.zw, level(0.0), int2(-2, 1)).g;\n"
	"  weights *= saturate(factor);\n"
	"}\n"
	"static float4 smaa_weights_ps(texture2d<float> edgesTex, sampler es, texture2d<float> areaTex, sampler sa, texture2d<float> searchTex, sampler ss, float2 texcoord, float2 pixcoord, thread float4 (&offset)[3], constant PostU &u) {\n"
	"  float4 weights = float4(0.0, 0.0, 0.0, 0.0);\n"
	"  float2 e = edgesTex.sample(es, texcoord).rg;\n"
	"  if (e.g > 0.0) {\n" /* edge at north */
	"    weights.rg = smaa_calculate_diag_weights(edgesTex, es, areaTex, sa, texcoord, e, u);\n"
	"    if (weights.r == -weights.g) {\n" /* weights.r + weights.g == 0.0: no diagonal, do horizontal/vertical */
	"      float2 d;\n"
	"      float3 coords;\n"
	"      coords.x = smaa_search_x_left(edgesTex, es, searchTex, ss, offset[0].xy, offset[2].x, u);\n"
	"      coords.y = offset[1].y;\n" /* = texcoord.y - 0.25 * SMAA_RT_METRICS.y (@CROSSING_OFFSET) */
	"      d.x = coords.x;\n"
	"      float e1 = edgesTex.sample(es, coords.xy, level(0.0)).r;\n"
	"      coords.z = smaa_search_x_right(edgesTex, es, searchTex, ss, offset[0].zw, offset[2].y, u);\n"
	"      d.y = coords.z;\n"
	"      d = abs(smaa_round(mad(u.k.zz, d, -pixcoord.xx)));\n" /* distances in pixel units */
	"      float2 sqrt_d = sqrt(d);\n" /* the areas texture is compressed quadratically */
	"      float e2 = edgesTex.sample(es, coords.zy, level(0.0), int2(1, 0)).r;\n"
	"      weights.rg = smaa_area(areaTex, sa, sqrt_d, e1, e2, 0.0);\n"
	"      coords.y = texcoord.y;\n"
	"      float2 hc = weights.rg;\n"
	"      smaa_horizontal_corners(edgesTex, es, hc, coords.xyzy, d);\n"
	"      weights.rg = hc;\n"
	"    } else e.r = 0.0;\n" /* a diagonal was found: skip vertical processing */
	"  }\n"
	"  if (e.r > 0.0) {\n" /* edge at west */
	"    float2 d;\n"
	"    float3 coords;\n"
	"    coords.y = smaa_search_y_up(edgesTex, es, searchTex, ss, offset[1].xy, offset[2].z, u);\n"
	"    coords.x = offset[0].x;\n"
	"    d.x = coords.y;\n"
	"    float e1 = edgesTex.sample(es, coords.xy, level(0.0)).g;\n"
	"    coords.z = smaa_search_y_down(edgesTex, es, searchTex, ss, offset[1].zw, offset[2].w, u);\n"
	"    d.y = coords.z;\n"
	"    d = abs(smaa_round(mad(u.k.ww, d, -pixcoord.yy)));\n"
	"    float2 sqrt_d = sqrt(d);\n"
	"    float e2 = edgesTex.sample(es, coords.xz, level(0.0), int2(0, 1)).g;\n"
	"    weights.ba = smaa_area(areaTex, sa, sqrt_d, e1, e2, 0.0);\n"
	"    coords.x = texcoord.x;\n"
	"    float2 vc = weights.ba;\n"
	"    smaa_vertical_corners(edgesTex, es, vc, coords.xyxz, d);\n"
	"    weights.ba = vc;\n"
	"  }\n"
	"  return weights;\n"
	"}\n"
	"static float4 smaa_blend_ps(texture2d<float> colorTex, sampler cs, texture2d<float> blendTex, sampler bs, float2 texcoord, float4 offset, constant PostU &u) {\n"
	"  float4 a;\n"
	"  a.x = blendTex.sample(bs, offset.xy).a;\n" /* right */
	"  a.y = blendTex.sample(bs, offset.zw).g;\n" /* top */
	"  a.wz = blendTex.sample(bs, texcoord).xz;\n" /* bottom / left */
	"  if (dot(a, float4(1.0, 1.0, 1.0, 1.0)) < 1e-5) return colorTex.sample(cs, texcoord, level(0.0));\n" /* no weight: the color passes through */
	"  bool h = max(a.x, a.z) > max(a.y, a.w);\n" /* max(horizontal) > max(vertical) */
	"  float4 blendingOffset = float4(0.0, a.y, 0.0, a.w);\n"
	"  float2 blendingWeight = a.yw;\n"
	"  if (h) { blendingOffset = float4(a.x, 0.0, a.z, 0.0); blendingWeight = a.xz; }\n"
	"  blendingWeight /= dot(blendingWeight, float2(1.0, 1.0));\n"
	"  float4 blendingCoord = mad(blendingOffset, float4(u.k.xy, -u.k.xy), texcoord.xyxy);\n"
	"  float4 color = blendingWeight.x * colorTex.sample(cs, blendingCoord.xy, level(0.0));\n" /* bilinear filtering mixes the pixel with the chosen neighbor */
	"  color += blendingWeight.y * colorTex.sample(cs, blendingCoord.zw, level(0.0));\n"
	"  return color;\n"
	"}\n"
	"fragment float4 smaa_edge_fs(VOut in [[stage_in]], texture2d<float> t [[texture(0)]], sampler s [[sampler(0)]], constant PostU &u [[buffer(0)]]) {\n"
	"  float2 uv = (in.pos.xy - u.origin) * u.rcp;\n"
	"  float4 offset[3];\n"
	"  offset[0] = mad(u.k.xyxy, float4(-1.0, 0.0, 0.0, -1.0), uv.xyxy);\n"
	"  offset[1] = mad(u.k.xyxy, float4( 1.0, 0.0, 0.0,  1.0), uv.xyxy);\n"
	"  offset[2] = mad(u.k.xyxy, float4(-2.0, 0.0, 0.0, -2.0), uv.xyxy);\n"
	"  return float4(smaa_luma_edge_detection(t, s, uv, offset, u), 0.0, 0.0);\n"
	"}\n"
	"fragment float4 smaa_weights_fs(VOut in [[stage_in]], texture2d<float> t [[texture(0)]], texture2d<float> t1 [[texture(1)]], texture2d<float> t2 [[texture(2)]], sampler s [[sampler(0)]], sampler s1 [[sampler(1)]], sampler s2 [[sampler(2)]], constant PostU &u [[buffer(0)]]) {\n"
	"  float2 uv = (in.pos.xy - u.origin) * u.rcp;\n"
	"  float2 pixcoord = uv * u.k.zw;\n"
	"  float4 offset[3];\n"
	"  offset[0] = mad(u.k.xyxy, float4(-0.25, -0.125,  1.25, -0.125), uv.xyxy);\n"
	"  offset[1] = mad(u.k.xyxy, float4(-0.125, -0.25, -0.125,  1.25), uv.xyxy);\n"
	"  offset[2] = mad(u.k.xxyy, float4(-2.0, 2.0, -2.0, 2.0) * u.grade.y, float4(offset[0].xz, offset[1].yw));\n"
	"  return smaa_weights_ps(t, s, t1, s1, t2, s2, uv, pixcoord, offset, u);\n"
	"}\n"
	"fragment float4 smaa_blend_fs(VOut in [[stage_in]], texture2d<float> t [[texture(0)]], texture2d<float> t1 [[texture(1)]], sampler s [[sampler(0)]], sampler s1 [[sampler(1)]], constant PostU &u [[buffer(0)]]) {\n"
	"  float2 uv = (in.pos.xy - u.origin) * u.rcp;\n"
	"  float4 offset = mad(u.k.xyxy, float4(1.0, 0.0, 0.0, 1.0), uv.xyxy);\n"
	"  return smaa_blend_ps(t, s, t1, s1, uv, offset, u);\n"
	"}\n";

/* an sRGB frame's bytes into a plain texture (post_srgb_raw): the read decodes them, this encodes them back */
static const char srgb_raw_msl[] =
	"#include <metal_stdlib>\n"
	"using namespace metal;\n"
	"struct VOut { float4 pos [[position]]; };\n"
	"fragment float4 srgb_raw_fs(VOut in [[stage_in]], texture2d<float> t [[texture(0)]], sampler s [[sampler(0)]]) {\n"
	"  float4 c = t.read(uint2(in.pos.xy));\n"
	"  float3 e = select(1.055 * powr(c.rgb, 1.0 / 2.4) - 0.055, 12.92 * c.rgb, c.rgb <= 0.0031308);\n"
	"  return float4(e, c.a);\n"
	"}\n";

typedef struct { float rcp[2], origin[2], k[4], grade[4], color[4], tones[4]; } PostU;
typedef struct { float exposure, contrast, exponent; int active; float color[4], tones[2]; } PostGrade;
static SDL_GPUShader *vs, *fs_fxaa, *fs_cas;
static SDL_GPUShader *fs_smaa_edge, *fs_smaa_weights, *fs_smaa_blend;
static SDL_GPUGraphicsPipeline *p_fxaa, *p_cas; static SDL_GPUTextureFormat cas_fmt = SDL_GPU_TEXTUREFORMAT_INVALID;
static SDL_GPUGraphicsPipeline *p_smaa_edge, *p_smaa_weights, *p_smaa_blend;
static SDL_GPUSampler *smp;
static SDL_GPUTexture *aa_tex, *out_tex; static uint32_t aa_w, aa_h, aa_l, out_w, out_h;
static SDL_GPUTextureFormat edge_format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
static SDL_GPUTexture *smaa_edges, *smaa_weights_tex, *area_tex, *search_tex; static uint32_t smaa_edges_w, smaa_edges_h, smaa_weights_w, smaa_weights_h;
static int smaa_state;   /* RECOMP_SMAA: 0 untried, 1 ready, -1 unavailable (the slots fall back to FXAA) */
static int broken;   /* a creation failed: say so once and fall back to the plain blit for the rest of the run */

static SDL_GPUShader *shader(SDL_GPUDevice *gpu, const char *entry, SDL_GPUShaderStage stage, int num_samplers) {
	SDL_GPUShaderCreateInfo ci = {0};
	if (SDL_GetGPUShaderFormats(gpu) & SDL_GPU_SHADERFORMAT_MSL) { ci.code = (const Uint8 *)post_msl; ci.code_size = sizeof post_msl; ci.entrypoint = entry; ci.format = SDL_GPU_SHADERFORMAT_MSL; }
	else {   /* Vulkan: the SPIR-V twins (runtime/gfx/shaders/post.vert, fxaa.frag, cas.frag, smaa_*.frag; vk_shaders.h) */
		const uint32_t *code = vk_post_vert; size_t size = sizeof vk_post_vert;
		if (!strcmp(entry, "fxaa_fs")) { code = vk_fxaa_frag; size = sizeof vk_fxaa_frag; }
		else if (!strcmp(entry, "cas_fs")) { code = vk_cas_frag; size = sizeof vk_cas_frag; }
		else if (!strcmp(entry, "smaa_edge_fs")) { code = vk_smaa_edge_frag; size = sizeof vk_smaa_edge_frag; }
		else if (!strcmp(entry, "smaa_weights_fs")) { code = vk_smaa_weights_frag; size = sizeof vk_smaa_weights_frag; }
		else if (!strcmp(entry, "smaa_blend_fs")) { code = vk_smaa_blend_frag; size = sizeof vk_smaa_blend_frag; }
		ci.code = (const Uint8 *)code; ci.code_size = (Uint32)size; ci.entrypoint = "main"; ci.format = SDL_GPU_SHADERFORMAT_SPIRV;
	}
	ci.stage = stage;
	if (stage == SDL_GPU_SHADERSTAGE_FRAGMENT) { ci.num_samplers = num_samplers; ci.num_uniform_buffers = 1; }
	return SDL_CreateGPUShader(gpu, &ci);
}
static SDL_GPUGraphicsPipeline *pipeline(SDL_GPUDevice *gpu, SDL_GPUShader *fs, SDL_GPUTextureFormat fmt) {
	SDL_GPUColorTargetDescription ct = { .format = fmt };
	SDL_GPUGraphicsPipelineCreateInfo pi = {0};
	pi.vertex_shader = vs; pi.fragment_shader = fs; pi.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
	pi.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE; pi.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
	pi.target_info.color_target_descriptions = &ct; pi.target_info.num_color_targets = 1;
	return SDL_CreateGPUGraphicsPipeline(gpu, &pi);
}
static int codbod_post(void);
static int setup(SDL_GPUDevice *gpu, SDL_GPUTextureFormat swap_fmt) {
	if (broken) return 0;
	if (!vs) {
		vs = shader(gpu, "post_vs", SDL_GPU_SHADERSTAGE_VERTEX, 0); if (!codbod_post()) fs_fxaa = shader(gpu, "fxaa_fs", SDL_GPU_SHADERSTAGE_FRAGMENT, 1); fs_cas = shader(gpu, "cas_fs", SDL_GPU_SHADERSTAGE_FRAGMENT, 1);
		SDL_GPUSamplerCreateInfo sci = {0};
		sci.min_filter = sci.mag_filter = SDL_GPU_FILTER_LINEAR; sci.mipmap_mode = SDL_GPU_SAMPLERMIPMAPMODE_NEAREST;
		sci.address_mode_u = sci.address_mode_v = sci.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
		smp = SDL_CreateGPUSampler(gpu, &sci);
		if (vs && fs_fxaa) p_fxaa = pipeline(gpu, fs_fxaa, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM);
		if (!vs || !fs_cas || !smp || (!codbod_post() && !p_fxaa)) { SDL_Log("post: processing unavailable (%s): plain blit", SDL_GetError()); broken = 1; return 0; }
	}
	if (cas_fmt != swap_fmt) {
		if (p_cas) SDL_ReleaseGPUGraphicsPipeline(gpu, p_cas);
		p_cas = pipeline(gpu, fs_cas, swap_fmt); cas_fmt = swap_fmt;
		if (!p_cas) { SDL_Log("post: CAS pipeline unavailable (%s): plain blit", SDL_GetError()); broken = 1; return 0; }
	}
	return 1;
}

/* SMAA (RECOMP_SMAA): the port of the SMAA 1x reference implementation that replaces FXAA in the two
 * post_present slots when the gate is on. Any setup failure marks smaa_state -1 once and the slots
 * keep FXAA -- the AA must never disappear. The lookup tables are small static uploads (the
 * transfer-buffer pattern of gfx_gpu.c's dummy_texture): the area table 160x560 R8G8 and the search
 * table 64x16 R8 (smaa_luts.h), sampled LINEAR/CLAMP like the upstream LinearSampler binds. */
static SDL_GPUTexture *smaa_lut(SDL_GPUDevice *gpu, const unsigned char *bytes, uint32_t w, uint32_t h, SDL_GPUTextureFormat fmt) {
	const uint32_t bpp = fmt == SDL_GPU_TEXTUREFORMAT_R8G8_UNORM ? 2 : 1;
	SDL_GPUTextureCreateInfo ci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = fmt, .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER,
		.width = w, .height = h, .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
	SDL_GPUTexture *tex = SDL_CreateGPUTexture(gpu, &ci);
	if (!tex) return NULL;
	SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = w * h * bpp };
	SDL_GPUTransferBuffer *xb = SDL_CreateGPUTransferBuffer(gpu, &xci);
	if (!xb) { SDL_ReleaseGPUTexture(gpu, tex); return NULL; }
	void *map = SDL_MapGPUTransferBuffer(gpu, xb, false);
	memcpy(map, bytes, w * h * bpp);
	SDL_UnmapGPUTransferBuffer(gpu, xb);
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu);
	SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	SDL_GPUTextureTransferInfo src = { .transfer_buffer = xb, .pixels_per_row = w, .rows_per_layer = h };
	SDL_GPUTextureRegion dst = { .texture = tex, .w = w, .h = h, .d = 1 };
	SDL_UploadToGPUTexture(cp, &src, &dst, true);
	SDL_EndGPUCopyPass(cp);
	SDL_SubmitGPUCommandBuffer(cmd);
	SDL_ReleaseGPUTransferBuffer(gpu, xb);
	return tex;
}
static int smaa_ready(SDL_GPUDevice *gpu) {
	if (!smaa_state) {
		smaa_state = -1;
		fs_smaa_edge = shader(gpu, "smaa_edge_fs", SDL_GPU_SHADERSTAGE_FRAGMENT, 1);
		fs_smaa_weights = shader(gpu, "smaa_weights_fs", SDL_GPU_SHADERSTAGE_FRAGMENT, 3);
		fs_smaa_blend = shader(gpu, "smaa_blend_fs", SDL_GPU_SHADERSTAGE_FRAGMENT, 2);
		/* The edge pass writes two binary channels. No weight lookup uses BA. */
		if (fs_smaa_edge && SDL_GPUTextureSupportsFormat(gpu, SDL_GPU_TEXTUREFORMAT_R8G8_UNORM,
		        SDL_GPU_TEXTURETYPE_2D, SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET)) {
			p_smaa_edge = pipeline(gpu, fs_smaa_edge, SDL_GPU_TEXTUREFORMAT_R8G8_UNORM);
			if (p_smaa_edge) edge_format = SDL_GPU_TEXTUREFORMAT_R8G8_UNORM;
		}
		if (fs_smaa_edge && !p_smaa_edge) p_smaa_edge = pipeline(gpu, fs_smaa_edge, edge_format);
		if (fs_smaa_weights) p_smaa_weights = pipeline(gpu, fs_smaa_weights, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM);
		if (fs_smaa_blend) p_smaa_blend = pipeline(gpu, fs_smaa_blend, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM);
		area_tex = smaa_lut(gpu, smaa_area, SMAA_AREA_WIDTH, SMAA_AREA_HEIGHT, SDL_GPU_TEXTUREFORMAT_R8G8_UNORM);
		search_tex = smaa_lut(gpu, smaa_search, SMAA_SEARCH_WIDTH, SMAA_SEARCH_HEIGHT, SDL_GPU_TEXTUREFORMAT_R8_UNORM);
		if (vs && fs_smaa_edge && fs_smaa_weights && fs_smaa_blend && p_smaa_edge && p_smaa_weights && p_smaa_blend && area_tex && search_tex) smaa_state = 1;
		else {   /* the half-created set stays allocated on purpose: the house failed-singleton rule (as setup()/post_srgb_raw_ready() above), and smaa_state -1 makes it a bounded one-time leak */
			const char *what = !vs ? "post_vs shader" : !fs_smaa_edge ? "smaa_edge_fs shader" : !fs_smaa_weights ? "smaa_weights_fs shader"
				: !fs_smaa_blend ? "smaa_blend_fs shader" : !p_smaa_edge ? "smaa_edge pipeline" : !p_smaa_weights ? "smaa_weights pipeline"
				: !p_smaa_blend ? "smaa_blend pipeline" : !area_tex ? "area LUT" : "search LUT";
			SDL_Log("post: SMAA unavailable (%s: %s)", what, SDL_GetError());
		}
	}
	return smaa_state > 0;
}
static SDL_GPUTexture *ensure(SDL_GPUDevice *gpu, SDL_GPUTexture **t, uint32_t *tw, uint32_t *th, uint32_t *tl, uint32_t w, uint32_t h, uint32_t levels);   /* defined below, after post_prepare */
/* the SMAA chain into dst at w x h: luma edges -> blending weights (the two lookup tables bound) ->
 * neighborhood blend. The edges target is cleared every frame -- the edge pass discards non-edge
 * pixels and the weights pass must read zeros there (the SMAA integration notes' cleared-intermediates
 * rule); the other targets are written on every pixel. PostU.k carries SMAA_RT_METRICS for the passes
 * ((1/w, 1/h), (w, h)); 1: done, 0: failed (CoD keeps the unfiltered source on failure). */
static int smaa_pass(SDL_GPUDevice *gpu, SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *src, SDL_GPUTexture *dst, float w, float h, int quality) {
	static int logged;
	if (!ensure(gpu, &smaa_edges, &smaa_edges_w, &smaa_edges_h, NULL, (uint32_t)w, (uint32_t)h, 1) ||
	    !ensure(gpu, &smaa_weights_tex, &smaa_weights_w, &smaa_weights_h, NULL, (uint32_t)w, (uint32_t)h, 1)) {
		if (smaa_state == 1) SDL_Log("post: SMAA unavailable (%s: %s)", smaa_edges ? "smaa_weights texture" : "smaa_edges texture", SDL_GetError());
		smaa_state = -1;
		return 0;
	}
	/* Threshold, axial search steps, diagonal steps. Level 1 preserves SMAA High. */
	/* Preserve existing levels and cap search distances at the lookup table limits. */
	static const float profiles[][3] = {
		{.10f,16,8}, {.085f,20,10}, {.065f,24,12}, {.05f,32,16}
	};
	const float *q = profiles[quality >= 1 && quality <= 4 ? quality - 1 : 0];
	const PostU u = { { 1.0f / w, 1.0f / h }, { 0, 0 }, { 1.0f / w, 1.0f / h, w, h }, {q[0], q[1], q[2], 0} };
	const SDL_GPUViewport v = { 0, 0, w, h, 0.0f, 1.0f };
	SDL_GPUColorTargetInfo ct = { .texture = smaa_edges, .load_op = SDL_GPU_LOADOP_CLEAR, .store_op = SDL_GPU_STOREOP_STORE, .clear_color = { 0, 0, 0, 0 } };
	SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd, &ct, 1, NULL);
	SDL_SetGPUViewport(rp, &v);
	SDL_BindGPUGraphicsPipeline(rp, p_smaa_edge);
	const SDL_GPUTextureSamplerBinding color_binding = { .texture = src, .sampler = smp };
	SDL_BindGPUFragmentSamplers(rp, 0, &color_binding, 1);
	SDL_PushGPUFragmentUniformData(cmd, 0, &u, sizeof u);
	SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0);
	SDL_EndGPURenderPass(rp);
	const SDL_GPUTextureSamplerBinding weights_bindings[3] = { { .texture = smaa_edges, .sampler = smp }, { .texture = area_tex, .sampler = smp }, { .texture = search_tex, .sampler = smp } };
	ct = (SDL_GPUColorTargetInfo){ .texture = smaa_weights_tex, .load_op = SDL_GPU_LOADOP_DONT_CARE, .store_op = SDL_GPU_STOREOP_STORE };
	rp = SDL_BeginGPURenderPass(cmd, &ct, 1, NULL);
	SDL_SetGPUViewport(rp, &v);
	SDL_BindGPUGraphicsPipeline(rp, p_smaa_weights);
	SDL_BindGPUFragmentSamplers(rp, 0, weights_bindings, 3);
	SDL_PushGPUFragmentUniformData(cmd, 0, &u, sizeof u);
	SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0);
	SDL_EndGPURenderPass(rp);
	const SDL_GPUTextureSamplerBinding blend_bindings[2] = { { .texture = src, .sampler = smp }, { .texture = smaa_weights_tex, .sampler = smp } };
	ct = (SDL_GPUColorTargetInfo){ .texture = dst, .load_op = SDL_GPU_LOADOP_DONT_CARE, .store_op = SDL_GPU_STOREOP_STORE };
	rp = SDL_BeginGPURenderPass(cmd, &ct, 1, NULL);
	SDL_SetGPUViewport(rp, &v);
	SDL_BindGPUGraphicsPipeline(rp, p_smaa_blend);
	SDL_BindGPUFragmentSamplers(rp, 0, blend_bindings, 2);
	SDL_PushGPUFragmentUniformData(cmd, 0, &u, sizeof u);
	SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0);
	SDL_EndGPURenderPass(rp);
	if (!logged) {
        SDL_Log("post: SMAA level %d at %.0fx%.0f", quality, w, h);
        if (getenv("RECOMP_CODBOD_GRADE_TRACE"))
            fprintf(stderr, "post: SMAA level %d at %.0fx%.0f threshold %.3f steps %.0f diagonal %.0f\n", quality,w,h,q[0],q[1],q[2]);
        logged = 1;
    }
	return 1;
}

int post_prepare(SDL_GPUDevice *gpu, SDL_GPUTextureFormat swap_fmt) {
	return setup(gpu, swap_fmt);
}

static SDL_GPUTexture *ensure(SDL_GPUDevice *gpu, SDL_GPUTexture **t, uint32_t *tw, uint32_t *th, uint32_t *tl, uint32_t w, uint32_t h, uint32_t levels) {
	if (*t && *tw == w && *th == h && (!tl || *tl == levels)) return *t;
	if (*t) SDL_ReleaseGPUTexture(gpu, *t);
	SDL_GPUTextureCreateInfo ci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = t == &smaa_edges ? edge_format : SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
		.width = w, .height = h, .layer_count_or_depth = 1, .num_levels = levels, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
	*t = SDL_CreateGPUTexture(gpu, &ci); *tw = w; *th = h; if (tl) *tl = levels;
	return *t;
}
static void pass(SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *dst, SDL_GPULoadOp load, SDL_GPUGraphicsPipeline *p, SDL_GPUTexture *src,
                 float vx, float vy, float vw, float vh, float amount, int reference_levels, float airbase, PostGrade grade) {
	SDL_GPUColorTargetInfo ct = { .texture = dst, .load_op = load, .store_op = SDL_GPU_STOREOP_STORE, .clear_color = { 0, 0, 0, 1 } };
	SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd, &ct, 1, NULL);
	SDL_GPUViewport v = { vx, vy, vw, vh, 0.0f, 1.0f }; SDL_SetGPUViewport(rp, &v);
	SDL_BindGPUGraphicsPipeline(rp, p);
	SDL_GPUTextureSamplerBinding b = { .texture = src, .sampler = smp }; SDL_BindGPUFragmentSamplers(rp, 0, &b, 1);
	/* Keep a subtle midtone lift above the soft toe. Preserve
	 * full white and blend back to the calibrated airbase courtyard. */
	const float trim = reference_levels ? airbase : 0.0f;
	const float mid = reference_levels ? 1.0f - trim : 0.0f;
	PostU u = { { 1.0f / vw, 1.0f / vh }, { vx, vy },
	            { amount, 1.0f + mid / 254.0f + trim * (3.0f / 252.0f),
	              -mid / 254.0f - trim * (2.0f / 252.0f), mid * 0.875f + trim * 0.75f },
	            { grade.exposure, grade.contrast, grade.exponent * (1.0f - 0.005f * mid),
	              (float)(grade.active || reference_levels) },
	            { grade.color[0], grade.color[1], grade.color[2], grade.color[3] }, { grade.tones[0], grade.tones[1], 0, 0 } };
	SDL_PushGPUFragmentUniformData(cmd, 0, &u, sizeof u);
	SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0);
	SDL_EndGPURenderPass(rp);
	static int logged_quality;
	if (!logged_quality && p == p_fxaa && amount == 1.0f) {
		SDL_Log("post: maximum FXAA recorded at %.0fx%.0f", vw, vh);
		logged_quality = 1;
	}
}

/* an sRGB frame (src, R8G8B8A8_UNORM_SRGB) into the plain texture dst (R8G8B8A8_UNORM), byte for byte, as the display
 * scans its bytes out. Vulkan copies across the two formats; Metal refuses any copy between different pixel formats,
 * and a blit decodes, so before this every sRGB game on a Mac took its frame down to guest memory and back up each
 * present (gfx_gpu.c: a fence wait and 4.4 ms a frame in Borderlands 2, Killzone, LBP, Assassin's Creed III:
 * Liberation; 2026-11-23). 1: done; 0: unavailable (no MSL), the caller keeps the old way. */
static SDL_GPUGraphicsPipeline *srgb_raw_p; static int srgb_raw_state;   /* 0 untried, 1 ready, -1 unavailable */
int post_srgb_raw_ready(SDL_GPUDevice *gpu) {   /* (Metal only: Vulkan copies) */
	static SDL_GPUShader *v, *f;
	if (!srgb_raw_state) {
		srgb_raw_state = -1;
		if (!(SDL_GetGPUShaderFormats(gpu) & SDL_GPU_SHADERFORMAT_MSL)) return 0;
		SDL_GPUShaderCreateInfo ci = { .code = (const Uint8 *)post_msl, .code_size = sizeof post_msl, .entrypoint = "post_vs", .format = SDL_GPU_SHADERFORMAT_MSL, .stage = SDL_GPU_SHADERSTAGE_VERTEX };
		v = SDL_CreateGPUShader(gpu, &ci);
		SDL_GPUShaderCreateInfo cf = { .code = (const Uint8 *)srgb_raw_msl, .code_size = sizeof srgb_raw_msl, .entrypoint = "srgb_raw_fs", .format = SDL_GPU_SHADERFORMAT_MSL,
			.stage = SDL_GPU_SHADERSTAGE_FRAGMENT, .num_samplers = 1 };
		f = SDL_CreateGPUShader(gpu, &cf);
		if (v && f) {
			SDL_GPUColorTargetDescription ct = { .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM };
			SDL_GPUGraphicsPipelineCreateInfo pi = {0};
			pi.vertex_shader = v; pi.fragment_shader = f; pi.primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
			pi.rasterizer_state.cull_mode = SDL_GPU_CULLMODE_NONE; pi.rasterizer_state.fill_mode = SDL_GPU_FILLMODE_FILL;
			pi.target_info.color_target_descriptions = &ct; pi.target_info.num_color_targets = 1;
			srgb_raw_p = SDL_CreateGPUGraphicsPipeline(gpu, &pi);
		}
		if (!srgb_raw_p) { SDL_Log("post: sRGB present pass unavailable (%s): frames go through guest memory", SDL_GetError()); return 0; }
		if (!smp) {
			SDL_GPUSamplerCreateInfo sci = {0};
			sci.address_mode_u = sci.address_mode_v = sci.address_mode_w = SDL_GPU_SAMPLERADDRESSMODE_CLAMP_TO_EDGE;
			smp = SDL_CreateGPUSampler(gpu, &sci);
		}
		if (!smp) return 0;
		srgb_raw_state = 1;
	}
	return srgb_raw_state > 0;
}
int post_srgb_raw(SDL_GPUDevice *gpu, SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *src, SDL_GPUTexture *dst, uint32_t w, uint32_t h) {
	if (!post_srgb_raw_ready(gpu) || !src || !dst) return 0;
	SDL_GPUColorTargetInfo ct = { .texture = dst, .load_op = SDL_GPU_LOADOP_DONT_CARE, .store_op = SDL_GPU_STOREOP_STORE };
	SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd, &ct, 1, NULL);
	SDL_GPUViewport vp = { 0, 0, (float)w, (float)h, 0.0f, 1.0f }; SDL_SetGPUViewport(rp, &vp);
	SDL_BindGPUGraphicsPipeline(rp, srgb_raw_p);
	SDL_GPUTextureSamplerBinding b = { .texture = src, .sampler = smp }; SDL_BindGPUFragmentSamplers(rp, 0, &b, 1);
	SDL_DrawGPUPrimitives(rp, 3, 1, 0, 0);
	SDL_EndGPURenderPass(rp);
	return 1;
}

/* RefGamm: the title already renders full-range RGB. Preserve the endpoints
 * and fold the measured SDR lift into the existing power pass so that
 * neutral settings and custom calibration use the same reference curve. */
static int codbod_reference_levels(SDL_GPUTextureFormat swap_fmt) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE"), *value = getenv("RECOMP_CODBOD_REFERENCE_LEVELS");
		enabled = title && value && !strcmp(title, "PCSB00232") && !strcmp(value, "1");
	}
	return enabled && (swap_fmt == SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM || swap_fmt == SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM);
}

static int codbod_post(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *id = getenv("RECOMP_TITLE");
		enabled = id && !strcmp(id, "PCSB00232");
	}
	return enabled;
}

/* Apply user controls to the calibrated SDR image, before host overlay UI. */
static PostGrade codbod_output_grade(SDL_GPUTextureFormat format) {
	if (!codbod_post() || (format != SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM && format != SDL_GPU_TEXTUREFORMAT_B8G8R8A8_UNORM))
		return (PostGrade){1, 1, 1, 0};
	float value[CODBOD_DISPLAY_OPTIONS];
	int active = 0;
	for (int i = 0; i < CODBOD_DISPLAY_OPTIONS; i++) {
		const CodBodDisplayOption *def = &codbod_display_options[i];
		char text[32];
		value[i] = codbod_display_parse(i, settings_str(def->key, "", text, sizeof text));
		active |= value[i] != def->neutral;
	}
	const float warmth = value[CODBOD_TEMPERATURE]/50, tint = value[CODBOD_TINT]/50;
	return (PostGrade){ exp2f(value[CODBOD_BRIGHTNESS] / 50.0f), 1.0f + value[CODBOD_CONTRAST] / 100.0f,
	                    1.0f / value[CODBOD_GAMMA], active,
	                    {1+.26f*warmth+.075f*tint, 1-.13f*tint, 1-.26f*warmth+.075f*tint, value[CODBOD_SATURATION]/100},
	                    {value[CODBOD_SHADOWS]/55, value[CODBOD_HIGHLIGHTS]/55} };
}

static int codbod_compare_sharpen(float *sharp) {
    static int initialized, previous_arm = -1;
    static uint64_t first;
    static float limit = 0.40f;
    if (!initialized) {
        initialized = 1;
        const char *title = getenv("RECOMP_TITLE");
        const char *setting = getenv("RECOMP_CODBOD_CAS_PROBE");
        if (title && !strcmp(title, "PCSB00232") && setting &&
            *setting >= '1' && *setting <= '9') {
            char *end;
            const uint64_t parsed = strtoull(setting, &end, 10);
            if (!*end && parsed <= UINT32_MAX) first = parsed;
            const char *off = getenv("RECOMP_CODBOD_CAS_PROBE_DISABLE");
            if (off && !strcmp(off, "1")) limit = 0.0f;
        }
    }
    if (!first) return 0;

    extern uint64_t display_frames(void);
    const uint64_t frame = display_frames();
    const int arm = codbod_cas_probe_arm(frame, first);
    *sharp = codbod_cas_probe_amount(*sharp, arm, limit);
    if (arm != previous_arm) {
        previous_arm = arm;
        SDL_Log("CoD CAS probe: frame %llu qpc %llu arm %c strength %.3f",
                (unsigned long long)frame, (unsigned long long)SDL_GetPerformanceCounter(),
                arm < 0 ? '-' : 'A' + arm, *sharp);
    }
    return arm >= 0;
}

/* the frame src (sw x sh, `levels` mip levels: window.c gives a frame over twice the window's size a mip
 * chain to downsample through) presented into the swapchain's rect (dx, dy, dw, dh) from its source
 * rect (px, py, pw, ph). 1: done (cleared outside the rect, as the plain blit does); 0: nothing done --
 * post-processing off or unavailable, the caller blits. */
int post_present_with_edge_mode(SDL_GPUDevice *gpu, SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *src,
                 uint32_t sw, uint32_t sh, uint32_t levels, float px, float py, float pw, float ph,
                 SDL_GPUTexture *swap, SDL_GPUTextureFormat swap_fmt, float dx, float dy, float dw, float dh,
                 int reconstructed, float airbase) {
	const char *e = getenv("RECOMP_POST_AA"), *k = getenv("RECOMP_SHARPEN"), *s = getenv("RECOMP_SMAA");
	extern int gfx_gpu_fsr_active(void);
	/* INSTR-31 phase 2: a forced tier's post-processing default (LOW/HANDHELD: none, to give the GPU time back) applies
	 * only when neither the environment nor the settings file says anything; legacy (no tier) is exactly today's
	 * `post_aa 1 / sharpen 0.35` defaults. A user's own setting always wins. */
	const RecompPolicy *pol = recomp_runtime_policy();
	const int tier_active = pol->tier != RECOMP_TIER_LEGACY;   /* a non-tier opt-in (legacy flag 0) must not apply the tier's post defaults (INSTR-30 critic 2 I-02) */
	const int tier_aa = tier_active ? (int)pol->post_aa : 1;
	const float tier_sharp = tier_active ? (float)pol->post_sharpen_pct / 100.0f : 0.35f;
	const int fixed_aa = codbod_post();
	/* The published image owns this decision. Keep profile values for
	 * menus, failed dispatches and switching FSR off. */
	const int temporal = fixed_aa && reconstructed;
	const int saved_quality = fixed_aa && !temporal ? settings_int("codbod_smaa_quality", 1) : 0;
	/* Older profiles may still request retired levels until the next save. */
	const int quality = saved_quality == 8 || saved_quality == 16 ? 4 : saved_quality;
	const int smaa = fixed_aa ? quality != 0 : (s && atoi(s) != 0);
	const int aa = smaa || (!fixed_aa && (e ? atoi(e) != 0 : settings_has("post_aa") ? settings_int("post_aa", 1) != 0 : tier_aa && !gfx_gpu_fsr_active()));   /* (FSR anti-aliases the 3D frame itself: FXAA/SMAA over it would only blur; the explicit SMAA gate is the owner's own opt-in, the double-edge caveat is theirs to take) */
	float sharp = k ? (float)atof(k) : settings_has("sharpen") ? (float)settings_float("sharpen", 0.35) : tier_sharp;
	if (sharp < 0) sharp = 0; if (sharp > 1) sharp = 1;
	const int compare_sharpen = !temporal && codbod_compare_sharpen(&sharp);
	if (temporal) sharp = 0.0f;
	static int trace_post = -1;
	if (trace_post < 0) trace_post = getenv("RECOMP_CODBOD_FSR_TRACE") != NULL;
	if (fixed_aa && trace_post)
		fprintf(stderr, "CoD post: reconstructed=%d aa=%d sharp=%.3f\n", temporal, aa, sharp);
	const int reference_levels = codbod_reference_levels(swap_fmt);
	const PostGrade grade = codbod_output_grade(swap_fmt);
	if ((!aa && sharp <= 0 && !reference_levels && !grade.active && !compare_sharpen) || !src || dw < 1 || dh < 1 || !setup(gpu, swap_fmt)) return 0;
	const float aa_quality = fixed_aa ? 1.0f : 0.0f;
	/* At a near-native size the final blit still provides fractional coverage after edge smoothing.
	 * Use the final grid for edge detection only when subsampling would erase it. */
	const int output_aa = fixed_aa && aa && pw >= 1.25f * dw && ph >= 1.25f * dh;
	uint32_t lv = 0;   /* the smallest level still at least the size it is drawn at (as window.c's own blit) */
	while (lv + 1 < levels && ph / (float)(2u << lv) >= dh && pw / (float)(2u << lv) >= dw) lv++;
	SDL_GPUTexture *cur = src;
	if (aa && !output_aa) {
		/* The only consumer of this copy is the explicit mip blit below.
		 * No reduction at native size, no unused tail when downsampling. */
		if (!ensure(gpu, &aa_tex, &aa_w, &aa_h, &aa_l, sw, sh, lv + 1)) return 0;
		int done = 0;
		if (smaa && smaa_ready(gpu)) done = smaa_pass(gpu, cmd, src, aa_tex, (float)sw, (float)sh, quality);
		if (!done && !fixed_aa) pass(cmd, aa_tex, SDL_GPU_LOADOP_DONT_CARE, p_fxaa, src, 0, 0, (float)sw, (float)sh, aa_quality, 0, 0.0f, (PostGrade){0});
		if (done || !fixed_aa) {
			if (lv) SDL_GenerateMipmapsForGPUTexture(cmd, aa_tex);
			cur = aa_tex;
		}
	}
	if (sharp <= 0 && !reference_levels && !output_aa && !grade.active && !compare_sharpen) {   /* AA only: the scaled blit straight into the swapchain */
		SDL_GPUBlitInfo bl = { .source = { .texture = cur, .mip_level = lv, .x = (Uint32)px >> lv, .y = (Uint32)py >> lv, .w = (Uint32)pw >> lv, .h = (Uint32)ph >> lv },
			.destination = { .texture = swap, .x = (Uint32)dx, .y = (Uint32)dy, .w = (Uint32)dw, .h = (Uint32)dh },
			.load_op = SDL_GPU_LOADOP_CLEAR, .clear_color = { 0, 0, 0, 1 }, .filter = SDL_GPU_FILTER_LINEAR };
		SDL_BlitGPUTexture(cmd, &bl);
		return 1;
	}
	/* Scale once, then apply sharpening and display levels in the same output pass. */
	uint32_t ow = (uint32_t)(dw + 0.5f), oh = (uint32_t)(dh + 0.5f);
	/* A one-to-one copy has no effect on a complete unscaled AA texture. */
	/* Reconstructed full-view input needs only a single linear sample
     * per output pixel before grading. Fold the near-native resize into
     * that sample. Larger reductions still need their explicit mip. */
    if (temporal && !aa && sharp == 0 && !lv && px == 0 && py == 0 &&
        pw == sw && ph == sh && sw <= 1.25f * dw && sh <= 1.25f * dh &&
        sw >= 0.8f * dw && sh >= 0.8f * dh && dw == ow && dh == oh) {
        static int logged_direct;
        if (trace_post && !logged_direct) {
            fprintf(stderr, "CoD post direct: %ux%u -> %ux%u\n", sw, sh, ow, oh);
            logged_direct = 1;
        }
        pass(cmd, swap, SDL_GPU_LOADOP_CLEAR, p_cas, src, dx, dy, dw, dh, 0, reference_levels, airbase, grade);
        return 1;
    }
    if (fixed_aa && !output_aa && cur == aa_tex && !lv && px == 0 && py == 0 &&
	    pw == sw && ph == sh && dw == sw && dh == sh) {
		pass(cmd, swap, SDL_GPU_LOADOP_CLEAR, p_cas, cur, dx, dy, dw, dh, sharp, reference_levels, airbase, grade);
		return 1;
	}
	if (!ensure(gpu, &out_tex, &out_w, &out_h, NULL, ow, oh, 1)) return 0;
	if (output_aa && !ensure(gpu, &aa_tex, &aa_w, &aa_h, &aa_l, ow, oh, 1)) return 0;
	SDL_GPUBlitInfo bl = { .source = { .texture = cur, .mip_level = lv, .x = (Uint32)px >> lv, .y = (Uint32)py >> lv, .w = (Uint32)pw >> lv, .h = (Uint32)ph >> lv },
		.destination = { .texture = out_tex, .w = ow, .h = oh }, .load_op = SDL_GPU_LOADOP_DONT_CARE, .filter = SDL_GPU_FILTER_LINEAR };
	SDL_BlitGPUTexture(cmd, &bl);
	cur = out_tex;
	if (output_aa && smaa_ready(gpu) && smaa_pass(gpu, cmd, out_tex, aa_tex, (float)ow, (float)oh, quality))
		cur = aa_tex;
	pass(cmd, swap, SDL_GPU_LOADOP_CLEAR, p_cas, cur, dx, dy, (float)ow, (float)oh, sharp, reference_levels, airbase, grade);
	return 1;
}

/* A synchronous graphics replay consumes the just-presented frame. The live
 * window instead supplies the mode stored beside the selected frame slot. */
int post_present(SDL_GPUDevice *gpu, SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *src, uint32_t sw, uint32_t sh, uint32_t levels,
                 float px, float py, float pw, float ph, SDL_GPUTexture *swap, SDL_GPUTextureFormat swap_fmt, float dx, float dy, float dw, float dh) {
	return post_present_with_edge_mode(gpu, cmd, src, sw, sh, levels, px, py, pw, ph, swap, swap_fmt,
	                                   dx, dy, dw, dh, gfx_codbod_fine_edge_aa(), gfx_codbod_airbase_weight());
}

/* The affected Vita title can emit a brief warm rectangle across one side
 * of the completed image. Compare the current frame to the last published
 * frame on the GPU, before upscaling or drawing host UI. */
#include "wash_shaders.h"
static SDL_GPUGraphicsPipeline *wash_pipe;
static SDL_GPUSampler *wash_sampler;

int post_wash_prepare(SDL_GPUDevice *gpu) {
    static int initialized;
    if (!initialized) {
        initialized = 1;
        const char *driver = SDL_GetGPUDeviceDriver(gpu);
        if (!driver || strcmp(driver, "vulkan")) return 0;
        const Uint64 started = SDL_GetTicksNS();
        SDL_GPUShaderCreateInfo info = { .code = (const Uint8 *)wash_vert, .code_size = sizeof wash_vert,
            .entrypoint = "main", .format = SDL_GPU_SHADERFORMAT_SPIRV, .stage = SDL_GPU_SHADERSTAGE_VERTEX, .num_samplers = 2, .num_uniform_buffers = 1 };
        SDL_GPUShader *v = SDL_CreateGPUShader(gpu, &info);
        info.code = (const Uint8 *)wash_frag; info.code_size = sizeof wash_frag; info.stage = SDL_GPU_SHADERSTAGE_FRAGMENT; info.num_uniform_buffers = 0;
        SDL_GPUShader *f = SDL_CreateGPUShader(gpu, &info);
        SDL_GPUColorTargetDescription ct = { .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM };
        SDL_GPUGraphicsPipelineCreateInfo pi = { .vertex_shader = v, .fragment_shader = f,
            .primitive_type = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST, .target_info = { .color_target_descriptions = &ct, .num_color_targets = 1 } };
        if (v && f) wash_pipe = SDL_CreateGPUGraphicsPipeline(gpu, &pi);
        if (v) SDL_ReleaseGPUShader(gpu,v);
        if (f) SDL_ReleaseGPUShader(gpu,f);
        SDL_GPUSamplerCreateInfo si = { .min_filter = SDL_GPU_FILTER_LINEAR, .mag_filter = SDL_GPU_FILTER_LINEAR };
        if (wash_pipe) wash_sampler = SDL_CreateGPUSampler(gpu, &si);
        SDL_Log("half-screen wash pass: %s (%.2f ms)", wash_pipe && wash_sampler ? "ready" : SDL_GetError(),
                (SDL_GetTicksNS() - started) / 1e6);
        if (wash_pipe && !wash_sampler) {
            SDL_ReleaseGPUGraphicsPipeline(gpu, wash_pipe);
            wash_pipe = NULL;
        }
    }
    return wash_pipe && wash_sampler;
}

int post_wash_history(SDL_GPUDevice *gpu, SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *src,
                      SDL_GPUTexture *previous, SDL_GPUTexture *dst, uint32_t w, uint32_t h, int raw, uint32_t history_mode) {
    static SDL_GPUTexture *plain;
    static uint32_t pw, ph;
    if (!post_wash_prepare(gpu)) return 0;
    if (raw) {
        if (!ensure(gpu,&plain,&pw,&ph,NULL,w,h,1)) return 0;
        SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
        SDL_GPUTextureLocation from = { .texture = src }, to = { .texture = plain };
        SDL_CopyGPUTextureToTexture(cp,&from,&to,w,h,1,false);
        SDL_EndGPUCopyPass(cp);
        src = plain;
    }
    const uint32_t history_uniform[4] = { history_mode };
    SDL_PushGPUVertexUniformData(cmd, 0, history_uniform, sizeof history_uniform);
    SDL_GPUColorTargetInfo target = { .texture = dst, .load_op = SDL_GPU_LOADOP_DONT_CARE, .store_op = SDL_GPU_STOREOP_STORE };
    SDL_GPURenderPass *rp = SDL_BeginGPURenderPass(cmd,&target,1,NULL);
    SDL_GPUTextureSamplerBinding inputs[] = { { .texture = src, .sampler = wash_sampler }, { .texture = previous, .sampler = wash_sampler } };
    SDL_BindGPUGraphicsPipeline(rp,wash_pipe);
    SDL_BindGPUVertexSamplers(rp,0,inputs,2);
    SDL_BindGPUFragmentSamplers(rp,0,inputs,2);
    SDL_DrawGPUPrimitives(rp,3,1,0,0);
    SDL_EndGPURenderPass(rp);
    return 1;
}

/* Standalone replay controls use the unbounded filter unless they supply history tags. */
int post_wash(SDL_GPUDevice *gpu, SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *src,
              SDL_GPUTexture *previous, SDL_GPUTexture *dst, uint32_t w, uint32_t h, int raw) {
    return post_wash_history(gpu, cmd, src, previous, dst, w, h, raw, 0);
}
