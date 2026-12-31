#include "codbod_gxp_version.h"
/* Campaign Scaleform objects that share the font atlas with the rest of the HUD. */
#include "codbod_square_glyph.h"

static int codbod_hud_hostiles;
static int codbod_hud_story_ui;
static int codbod_hud_banner_kind = -1;
static unsigned codbod_hud_banner_parts;

static void codbod_hud_reset_messages(void) {
	codbod_hud_hostiles = 0;
	codbod_hud_story_ui = 0;
	codbod_hud_banner_kind = -1;
	codbod_hud_banner_parts = 0;
}

static void codbod_hud_note_hostiles_map(const GfxDraw *d) {
	const GfxTexture *t = &d->tex[0];
	if (codbod_hud_hostiles || d->vprog != CODBOD_GXP(0x8196f110u, 0x8195fe40u) || d->fprog != CODBOD_GXP(0x819785c0u, 0x819692e0u) ||
	    !t->data || t->format != 0x87000000u || t->width != 512 || t->height != 512)
		return;
	/* Hostiles uses the multiplayer plates in its single-player HUD. */
	switch (hash_bytes(G(t->data), 512 * 512)) {
	case 0x381aad16045a0c87ull: case 0xda6105848ca92c8dull: case 0xe26b723e6fa117a2ull:
	case 0xc7e2eced1b91432aull: case 0x302f715d7d3275e9ull: case 0xf401bde1dc2bf86full:
		codbod_hud_hostiles = 1;
		break;
	}
}

static const GfxAttr *codbod_hud_text_color(const GfxDraw *d) {
	const GfxTexture *t = &d->tex[0];
	if (!d->indices || d->nattr < 2 || t->format != 0x7000u ||
	    t->width != 1024 || t->height != 1024)
		return 0;
	const GfxAttr *color = &d->attr[1];
	if (color->reg != 4 || color->format != 4 || color->comps != 4 ||
	    color->stream >= d->nstream || !d->stream[color->stream])
		return 0;
	return color;
}

static uint32_t codbod_hud_vertex_tint(const GfxDraw *d, const GfxAttr *color, uint32_t index) {
	const uint32_t vertex = d->index_format ? RD32(d->indices + index * 4) : RD16(d->indices + index * 2);
	return RD32(d->stream[color->stream] + vertex * d->stride[color->stream] + color->offset) & 0x00ffffffu;
}

static int codbod_hud_read_text_tint(const GfxDraw *d, uint32_t *rgb) {
	const GfxAttr *color = codbod_hud_text_color(d);
	if (!color) return 0;
	*rgb = codbod_hud_vertex_tint(d, color, 0);
	return 1;
}

static int codbod_hud_text_tint(const GfxDraw *d, uint32_t *rgb) {
	return d->vprog == CODBOD_GXP(0x8196cd40u, 0x8195da70u) && d->fprog == CODBOD_GXP(0x8197bf30u, 0x8196cc50u) && codbod_hud_read_text_tint(d, rgb);
}

enum { CODBOD_XP_TINT = 0x95e6d1u };

static int codbod_hud_xp_bounds(const GfxDraw *d, uint32_t rgb) {
	if (d->count < 24 || d->count > 72 || d->count % 6) return 0;
	/* Text_XP and its shadow animate around the center of this band.
	 * Their draw can arrive in a different scene from the minimap. */
	float b[4];
	return codbod_hud_rect(d, b) && b[0] >= 381 && b[1] <= 581 && b[2] >= 142 && b[3] <= 204 &&
	       (rgb != 0 || fabsf(b[0] + b[1] - 960) <= 16);
}

static uint32_t codbod_hud_xp_shadow_end(const GfxDraw *d, uint32_t first, uint32_t end);

static int codbod_hud_xp_text(const GfxDraw *d) {
	uint32_t rgb;
	return codbod_hud_text_tint(d, &rgb) && codbod_hud_xp_bounds(d, rgb) &&
	       (rgb == CODBOD_XP_TINT || (rgb == 0 && codbod_hud_xp_shadow_end(d, 0, d->count) == d->count));
}

static GfxDraw codbod_hud_index_slice(const GfxDraw *d, uint32_t first, uint32_t count) {
	GfxDraw part = *d;
	part.indices += first * (d->index_format ? 4 : 2);
	part.count = count;
	return part;
}

static int codbod_hud_text_program(const GfxDraw *d) {
	return (d->vprog == CODBOD_GXP(0x8196cd40u, 0x8195da70u) && d->fprog == CODBOD_GXP(0x8197bf30u, 0x8196cc50u)) ||
	       (d->vprog == CODBOD_GXP(0x8196d080u, 0x8195ddb0u) && d->fprog == CODBOD_GXP(0x8197c020u, 0x8196cd40u));
}

static int codbod_hud_ammo_prompt_style(uint32_t color, uint32_t matrix_y) {
	/* Prompt_Ammo supplies its yellow or blue fill as a color transform.
	 * Vertex RGBA is white. Alpha can animate without changing the owner. */
	if (RD32(matrix_y + 4) != 0xb940c0c1u || RD32(matrix_y + 12) != 0xbe5b7b80u ||
	    RD32(color + 16) || RD32(color + 20) || RD32(color + 24)) return 0;
	const uint32_t red = RD32(color), green = RD32(color + 4), blue = RD32(color + 8);
	return (red == 0x3f800000u && green == 0x3f800000u && blue == 0) ||
	       (red == 0x3f38b8b9u && green == 0x3f55d5d7u && blue == 0x3f66e6e8u);
}

static int codbod_hud_ammo_prompt_bounds(const GfxDraw *d) {
	if (d->count < 24 || d->count > 132) return 0;
	float rect[4];
	return codbod_hud_rect(d, rect) && rect[0] >= 360 && rect[1] <= 600 &&
	       rect[2] >= 330 && rect[3] <= 366 && fabsf(rect[0] + rect[1] - 960) <= 12;
}

static int codbod_hud_ammo_prompt_standalone(const GfxDraw *d) {
	uint32_t color;
	return d->vuniforms && d->prim == 0 && d->count % 6 == 0 && codbod_hud_full_viewport(d) &&
	       codbod_hud_text_tint(d, &color) && color == 0xffffffu &&
	       codbod_hud_ammo_prompt_style(d->vuniforms + 32, d->vuniforms + 16) &&
	       codbod_hud_ammo_prompt_bounds(d);
}

static uint32_t codbod_hud_packed_ammo_prompt(const GfxDraw *d, uint32_t *offset) {
	if ((!gfx_prompt_square && !codbod_hud_layout[CODBOD_AMMO_PROMPT].changed) || !codbod_hud_has_owner(CODBOD_AMMO) ||
	    !codbod_hud_text_program(d) || !d->vuniforms || d->prim != 0 ||
	    d->nattr < 4 || d->count < 24 || d->count > 768 || d->count % 6 || !codbod_hud_full_viewport(d))
		return 0;
	const GfxAttr *color = codbod_hud_text_color(d), *selector = &d->attr[3];
	if (!color || selector->reg != 12 || selector->format != 0 || selector->comps != 1 ||
	    selector->stream >= d->nstream || !d->stream[selector->stream]) return 0;

	uint32_t start = 0;
	for (uint32_t i = 0; i <= d->count; i += 6) {
		if (i < d->count && codbod_hud_vertex_tint(d, color, i) == 0xffffffu) {
			const uint32_t index = d->index_format ? RD32(d->indices + i * 4) : RD16(d->indices + i * 2);
			const uint32_t slot = RD8(d->stream[selector->stream] + d->stride[selector->stream] * index + selector->offset);
			const uint32_t uniforms = d->vuniforms + slot * 64;
			const GfxDraw glyph = codbod_hud_index_slice(d, i, 6);
			if (slot < 16 && codbod_hud_ammo_prompt_style(uniforms, uniforms + 48) &&
			    codbod_hud_inside(&glyph, 360, 600, 330, 366)) continue;
		}
		if (i > start) {
			const GfxDraw span = codbod_hud_index_slice(d, start, i - start);
			if (codbod_hud_ammo_prompt_bounds(&span)) {
				*offset = start;
				return span.count;
			}
		}
		start = i + 6;
	}
	return 0;
}

static int codbod_hud_glyph_uv(const GfxDraw *d, uint32_t first, int bounds[4]) {
	const GfxTexture *t = &d->tex[0];
	if (!t->data || (t->u_mode & 0x30u) || d->nattr < 3) return 0;
	const GfxAttr *uv = &d->attr[2];
	if (uv->reg != 8 || uv->format != 9 || uv->comps != 2 || uv->stream >= d->nstream || !d->stream[uv->stream])
		return 0;
	int x0 = 1024, y0 = 1024, x1 = 0, y1 = 0;
	for (uint32_t i = first; i < first + 6; i++) {
		const uint32_t index = d->index_format ? RD32(d->indices + i * 4) : RD16(d->indices + i * 2);
		const uint32_t ptr = d->stream[uv->stream] + index * d->stride[uv->stream] + uv->offset;
		float p[2];
		memcpy(p, G(ptr), sizeof p);
		if (!isfinite(p[0]) || !isfinite(p[1]) || p[0] < 0 || p[0] > 1 || p[1] < 0 || p[1] > 1)
			return 0;
		const int x = (int)(p[0] * 1024 + 0.5f), y = (int)(p[1] * 1024 + 0.5f);
		if (x < x0) x0 = x;
		if (y < y0) y0 = y;
		if (x > x1) x1 = x;
		if (y > y1) y1 = y;
	}
	bounds[0] = x0; bounds[1] = y0; bounds[2] = x1; bounds[3] = y1;
	return 1;
}

static uint32_t codbod_hud_glyph_mask(const GfxDraw *d, uint32_t first, int width, int height) {
	int b[4];
	if (!codbod_hud_glyph_uv(d, first, b) || b[2]-b[0] != width ||
	    (b[3]-b[1] != height && b[3]-b[1] != height + 1)) return 0;
	uint32_t hash = 2166136261u;
	for (int y = b[1]; y < b[3]; y++) {
		const uint8_t *row = G(d->tex[0].data + (uint32_t)y * 1024u);
		for (int x = b[0]; x < b[2]; x++) hash = (hash ^ row[x]) * 16777619u;
	}
	return hash;
}

static int codbod_hud_square_glyph(const GfxDraw *d, uint32_t first) {
	int b[4];
	if (!codbod_hud_glyph_uv(d, first, b)) return 0;
	const uint8_t *atlas = G(d->tex[0].data);
	for (unsigned i = 0; i < sizeof codbod_square_glyphs / sizeof *codbod_square_glyphs; ++i) {
		const CodBodSquareGlyph *glyph = &codbod_square_glyphs[i];
		const int side = (int)glyph->size + 2;
		if (abs(b[2]-b[0]-side)>4 || abs(b[3]-b[1]-side)>4) continue;
		for (int y = b[1]-2; y <= b[1]+2; ++y) for (int x = b[0]-2; x <= b[0]+2; ++x)
			if (x>=0 && y>=0 && x+side<=1024 && y+side<=1024 &&
			    codbod_square_glyph_at(atlas + y*1024 + x, glyph)) return 1;
	}
	return 0;
}

/* Some actions have no pickup sprite. Locate the row by the bound
 * Square glyph so a neighbouring reload row keeps its own transform. */
static int codbod_interaction_cell(const GfxDraw *d, uint32_t first) {
    const GfxDraw glyph = codbod_hud_index_slice(d, first, 6);
    return codbod_hud_inside(&glyph, 0, 960, 367, 427);
}

static uint32_t codbod_interaction_span(const GfxDraw *d, uint32_t *offset) {
    if (!codbod_hud_layout[CODBOD_INTERACT].changed || !codbod_hud_full_viewport(d) ||
        !codbod_hud_has_owner(CODBOD_INTERACT) || !codbod_hud_text_color(d) || d->count % 6) return 0;
    for (uint32_t key = 0; key < d->count; key += 6) {
        if (!codbod_hud_square_glyph(d, key) || !codbod_interaction_cell(d, key)) continue;
        uint32_t first = key, end = key + 6;
        while (first >= 6 && codbod_interaction_cell(d, first - 6)) first -= 6;
        while (end < d->count && codbod_interaction_cell(d, end)) end += 6;
        *offset = first;
        return end - first;
    }
    return 0;
}

static void codbod_hud_note_interaction(const GfxDraw *d) {
	if (!codbod_hud_text_program(d) || !codbod_hud_text_color(d) || d->count % 6) return;
	for (uint32_t first = 0; first < d->count; first += 6) {
		if (!codbod_hud_square_glyph(d, first)) continue;
		const GfxDraw key = codbod_hud_index_slice(d, first, 6);
		/* The separate reload prompt is above the interaction line. */
		if (codbod_hud_inside(&key, 88, 872, 367, 427)) {
			codbod_note_owner(CODBOD_INTERACT);
			codbod_qol_note(CODQ_INTERACT);
			return;
		}
	}
}

static int codbod_hud_reload_run_glyph(const GfxDraw *d, const GfxAttr *color,
                                        uint32_t index, uint32_t tint) {
	const GfxDraw glyph = codbod_hud_index_slice(d, index, 6);
	return codbod_hud_vertex_tint(d, color, index)==tint && codbod_hud_inside(&glyph, 360, 600, 330, 366);
}

static uint32_t codbod_hud_reload_prompt_span(const GfxDraw *d, uint32_t *offset) {
	const GfxAttr *color = codbod_hud_text_color(d);
	if (!gfx_prompt_square || !color || !codbod_hud_full_viewport(d) || d->count % 6) return 0;
	/* Fade transitions can batch the stock reload and pickup rows together.
	 * The Square cell and the authored reload band still identify its row. */
	for (uint32_t key = 0; key < d->count; key += 6) {
		if (!codbod_hud_square_glyph(d, key)) continue;
		const uint32_t tint = codbod_hud_vertex_tint(d, color, key);
		if (!codbod_hud_reload_run_glyph(d, color, key, tint)) continue;
		uint32_t first = key, last = key + 6;
		while (first >= 6 && codbod_hud_reload_run_glyph(d, color, first-6, tint)) first -= 6;
		while (last < d->count && codbod_hud_reload_run_glyph(d, color, last, tint)) last += 6;
		const GfxDraw row = codbod_hud_index_slice(d, first, last-first);
		if (codbod_hud_ammo_prompt_bounds(&row)) {
			*offset = first;
			return row.count;
		}
	}
	return 0;
}

static uint32_t codbod_hud_xp_shadow_end(const GfxDraw *d, uint32_t first, uint32_t end) {
	if (end - first < 24) return first;
	const uint32_t plus = codbod_hud_glyph_mask(d, first, 16, 15);
	if (plus != 0x374f0504u && plus != 0xc4084e04u) return first;
	/* In the real atlas the +, x and p shadow tiles carry these exact
	 * masks at two adjacent raster sizes. Match their bytes, since slots
	 * move whenever Scaleform allocates the atlas in a different order. */
	for (uint32_t at = first + 12; at + 12 <= end && at - first <= 60; at += 6) {
		const uint32_t x = codbod_hud_glyph_mask(d, at, 13, 15);
		if (x != 0x7328bebeu && x != 0x746499fau) continue;
		const uint32_t p = codbod_hud_glyph_mask(d, at + 6, 13, 16);
		if (p != 0x786f3e9du && p != 0x72ee9c9bu) continue;
		const GfxDraw label = codbod_hud_index_slice(d, first, at + 12 - first);
		float b[4];
		if (codbod_hud_rect(&label, b) && b[0] >= 360 && b[1] <= 600 && b[2] >= 125 && b[3] <= 220 &&
		    fabsf(b[0] + b[1] - 960) <= 24)
			return at + 12;
	}
	return first;
}

enum { CODBOD_CLOCK_INDICES = 48 };

static int codbod_hud_countdown_text(const GfxDraw *d, uint32_t rgb) {
	return d->count == CODBOD_CLOCK_INDICES && (rgb == 0x0000ffu || rgb == 0xffffffu) &&
	       codbod_hud_inside(d, 370, 590, 4, 80);
}

static int codbod_hud_packed_clock(const GfxDraw *part, uint32_t rgb, uint32_t *offset) {
	if ((rgb != 0x0000ffu && rgb != 0xffffffu) || part->count < CODBOD_CLOCK_INDICES) return 0;
	if (part->count == CODBOD_CLOCK_INDICES) {
		*offset = 0;
		return codbod_hud_countdown_text(part, rgb);
	}
	float rect[4];
	if (!codbod_hud_rect(part, rect) || rect[0] > 590 || rect[1] < 370 || rect[2] > 80 || rect[3] < 4)
		return 0;

	/* The white countdown may share its tint with the wounded hint.
	 * Select the eight consecutive quads in the clock band, regardless of batch order. */
	uint32_t count = 0;
	for (uint32_t i = 0; i < part->count; i += 6) {
		const GfxDraw glyph = codbod_hud_index_slice(part, i, 6);
		if (codbod_hud_inside(&glyph, 370, 590, 4, 80)) {
			count += 6;
		} else {
			if (count == CODBOD_CLOCK_INDICES) {
				*offset = i - count;
				return 1;
			}
			count = 0;
		}
	}
	*offset = part->count - count;
	return count == CODBOD_CLOCK_INDICES;
}

static int codbod_hud_subtitle_text(const GfxDraw *d, uint32_t rgb) {
	float rect[4];
	return (rgb == 0 || rgb == 0xffffffu) && codbod_hud_rect(d, rect) &&
	       rect[0] >= 16 && rect[1] <= 944 && rect[2] >= 450 && rect[3] <= 504 &&
	       fabsf(rect[0] + rect[1] - 960) <= 16;
}

static int codbod_hud_elapsed_text(const GfxDraw *d, uint32_t rgb) {
	if (codbod_hud_hostiles || d->count < 24 || (rgb != 0xe6d5b8u && rgb != 0)) return 0;
	float b[4];
	return codbod_hud_rect(d, b) && b[2] >= 455 && b[3] <= 482 &&
	       ((b[0] >= 58 && b[0] <= 65 && b[1] <= 155) ||
	        (b[0] >= 153 && b[1] >= 185 && b[1] <= 201 && d->count == 30));
}

static int codbod_hud_early_text_element(const GfxDraw *d) {
	uint32_t rgb;
	if (!codbod_hud_text_tint(d, &rgb)) return -1;
	/* Timer layers can precede the minimap during the opening sequence. */
	if (codbod_hud_countdown_text(d, rgb)) {
		codbod_hud_story_ui = 1;
		return codbod_hud_layout[CODBOD_COUNTDOWN].changed ? CODBOD_COUNTDOWN : -1;
	}
	if (codbod_hud_elapsed_text(d, rgb)) {
		codbod_hud_story_ui = 1;
		return codbod_hud_layout[CODBOD_TIMER].changed ? CODBOD_TIMER : -1;
	}
	if ((codbod_hud_story_ui || codbod_mission_hud) && codbod_hud_layout[CODBOD_SUBTITLES].changed &&
	    codbod_hud_subtitle_text(d, rgb))
		return CODBOD_SUBTITLES;
	return -1;
}

static int codbod_hud_text_part(const GfxDraw *d) {
	uint32_t rgb;
	if (!codbod_hud_read_text_tint(d, &rgb)) return -1;
	if (codbod_hud_countdown_text(d, rgb)) return CODBOD_COUNTDOWN;
	if (codbod_hud_subtitle_text(d, rgb)) return CODBOD_SUBTITLES;
	return -1;
}

static int codbod_hud_classify_split_text(const GfxDraw *d, GfxDraw parts[2], int ids[2]) {
	if (scene_target.width != 960 || scene_target.height != 544 || !d->viewport_set ||
	    d->viewport_disabled || d->vp_xscale != 480 || d->vp_yscale != -272 ||
	    d->vprog != CODBOD_GXP(0x8196d080u, 0x8195ddb0u) || d->fprog != CODBOD_GXP(0x8197c020u, 0x8196cd40u) || !d->indices ||
	    d->count <= 48 || d->count > 768 || d->count % 6)
		return 0;
	/* Scaleform can batch both movie clips as two consecutive index runs.
	 * Only separate them when both projected boxes identify their clips. */
	for (int first = 0; first < 2; first++) {
		parts[0] = parts[1] = *d;
		parts[0].count = first ? 48 : d->count - 48;
		parts[1].count -= parts[0].count;
		parts[1].indices += parts[0].count * (d->index_format ? 4 : 2);
		ids[0] = codbod_hud_text_part(&parts[0]);
		ids[1] = codbod_hud_text_part(&parts[1]);
		if (ids[first] == CODBOD_COUNTDOWN && ids[!first] == CODBOD_SUBTITLES) return 2;
	}
	return 0;
}

static int codbod_hud_split_text(const GfxDraw *d, GfxDraw parts[2], int ids[2]) {
	return (codbod_hud_story_ui || codbod_mission_hud) &&
	       (codbod_hud_layout[CODBOD_COUNTDOWN].changed || codbod_hud_layout[CODBOD_SUBTITLES].changed) &&
	       codbod_hud_classify_split_text(d, parts, ids);
}

static int codbod_hud_pickup_texture(uint64_t hash) {
	switch (hash) {
	case 0x338d5b1b49d9ac55ull: case 0xe63de380bd399cc7ull: case 0x69e4e4a410e5d549ull: case 0xfac238ffe68aa1c1ull:
	case 0xa0470b78fd4938d8ull: case 0xbb7b7ff91268729full: case 0x938a1d550edbb4cfull: case 0xcfaa31a851fe8d3bull:
	case 0xd52877aa0c0a44a9ull: case 0x6639d4f695733f18ull: case 0xeec12d2419df41b2ull: case 0x945cf2427ba225deull:
	case 0x85800abd63f6a496ull: case 0x8f5f912b693f09d6ull: case 0x8267bcad6e1c189eull: case 0x8176ea27c2dd3f04ull:
	case 0xf287ec90a4fa6dcdull: case 0x2eeed125b07bacedull: case 0x04378357aea94c3dull: case 0x1dcfe38b2e4559ddull:
	case 0xe8315f1b5363625full: case 0x9ca05666f4e3f911ull: case 0x264f77e0dd98aca1ull: case 0x6211829dc9340b97ull:
	case 0xab9f997162fdcc42ull: case 0x1d7e60274db6d512ull: case 0xc24d89c692e41d9cull: case 0xb78c61222a9e38a3ull:
		return 1; /* ui_hud_weapon_00…27 */
	default:
		return 0;
	}
}

static int codbod_hud_status_stars(const GfxDraw *d) {
	const GfxTexture *t = &d->tex[0];
	if (d->vprog != CODBOD_GXP(0x8196f650u, 0x81960380u) || d->fprog != CODBOD_GXP(0x819787e0u, 0x81969500u) || !t->data ||
	    t->format != 0x87000000u || t->width != 64 || t->height != 64 ||
	    !codbod_hud_inside(d, 44, 236, 393, 465))
		return 0;
	const uint64_t hash = hash_bytes(G(t->data), 64 * 64);
	return hash == 0x723caff4a843b2edull || hash == 0x4e91d1f065c54d56ull;
}

static int codbod_hud_status_text(const GfxDraw *d) {
	/* SpecialOps places right-aligned captions and left-aligned counters in four
	 * rows, starting at y459. The operations elapsed timer has its own anchors. */
	float b[4];
	if (!codbod_hud_rect(d, b) || b[0] < 8 || b[1] > 218 || b[2] < 457 || b[3] > 543)
		return 0;
	return codbod_hud_hostiles || b[2] >= 479 || (b[0] >= 98 && b[1] <= 151) ||
	       (b[0] >= 153 && d->count < 30);
}

static int codbod_hud_intel_heading(const GfxDraw *d, uint32_t rgb) {
	if ((rgb != 0xffff00u && rgb != 0xccc6adu) || !d->vuniforms ||
	    (d->count != 84 && d->count != 132) ||
	    RD32(d->vuniforms + 28) != 0x3f4a5a5au ||
	    !codbod_hud_inside(d, 185, 775, 0, 146)) return 0;
	/* All Intel events use the same headline within each supported locale.
	 * Match the first three atlas masks for the glow and fill independently. */
	static const struct { int width, height; uint32_t hash; } glyphs[2][2][3] = {
		{ {{44, 46, 0xc9a30f05u}, {45, 46, 0x76ee8cc9u}, {47, 46, 0x1ebb437bu}},
		  {{19, 28, 0xa1fdcd24u}, {32, 19, 0x7fc99d73u}, {30, 19, 0x641c7411u}} },
		{ {{50, 46, 0x96362802u}, {49, 46, 0x15a1ddceu}, {48, 46, 0xd364bf12u}},
		  {{21, 18, 0x4cfb37f2u}, {20, 15, 0x912d5250u}, {40, 15, 0x89b39172u}} },
	};
	const int locale = d->count == 132, pass = rgb != 0xffff00u;
	for (unsigned i = 0; i < 3; i++)
		if (codbod_hud_glyph_mask(d, 6 * i, glyphs[locale][pass][i].width, glyphs[locale][pass][i].height) !=
		    glyphs[locale][pass][i].hash) return 0;
	return 1;
}

static int codbod_hud_banner_element(const GfxDraw *d, uint32_t rgb) {
	/* HUD_SP draws the tinted heading and its glow before the white body
	 * and its black shadow. Wave headings are shorter and use the same pane. */
	if (codbod_hud_intel_heading(d, rgb)) {
		codbod_hud_banner_kind = CODBOD_INTEL;
		codbod_hud_banner_parts = 2;
		return CODBOD_INTEL;
	}
	const uint32_t y = d->vuniforms ? RD32(d->vuniforms + 28) : 0;
	const int native = d->vprog == CODBOD_GXP(0x8196cd40u, 0x8195da70u) && d->vuniforms && RD32(d->vuniforms + 12) == 0xbf1eeeee;
	if ((rgb == 0xffff00u || rgb == 0xccc6adu) && d->count >= 24 && d->count <= 132 &&
	    (native && y == 0x3f4a5a5au ? codbod_hud_inside(d, 60, 900, 0, 146) :
	                                 codbod_hud_inside(d, 104, 856, 47, 106))) {
		codbod_hud_banner_kind = d->count <= 54 ? CODBOD_WAVE : CODBOD_OBJECTIVES;
		codbod_hud_banner_parts = 2;
		return codbod_hud_banner_kind;
	}
	/* Intel shares the headline transform but its body sits a little higher. */
	const int intel = codbod_hud_banner_kind == CODBOD_INTEL;
	const uint32_t body_y = intel ? 0x3f32d2d3u : 0x3f29696au;
	if (codbod_hud_banner_parts && (rgb == 0 || rgb == 0xffffffu) &&
	    d->count >= 12 &&
	    (native ? (y == body_y && codbod_hud_inside(d, 35, 925, 85, 157)) :
	              (!intel && codbod_hud_inside(d, 120, 840, 87, 146)))) {
		codbod_hud_banner_parts--;
		return codbod_hud_banner_kind;
	}
	return -1;
}

/* Shared upper-centre instructions and warnings. Exclude the clock,
 * side counters, floating score, and the separately editable scope text. */
static int codbod_hud_notice(const GfxDraw *d, uint32_t rgb) {
	if (!codbod_mission_hud || !codbod_hud_layout[CODBOD_NOTICES].changed ||
	    !d->count || d->count % 6 || d->count > 1152 || rgb == CODBOD_XP_TINT)
		return 0;
	if (d->vprog == CODBOD_GXP(0x8196cd40u, 0x8195da70u) && d->vuniforms &&
	    RD32(d->vuniforms + 12) == 0xbf6eeeefu && RD32(d->vuniforms + 28) == 0x3f11e1e2u)
		return 0;
	float b[4];
	if (!codbod_hud_rect(d, b) || b[2] < 60 || b[3] > 232 ||
	    b[0] < -4 || b[1] > 964 || b[1] < 305 || b[0] > 655) return 0;
	if (rgb == 0 && codbod_hud_xp_bounds(d, rgb) &&
	    codbod_hud_xp_shadow_end(d, 0, d->count) == d->count) return 0;
	return 1;
}

static int codbod_hud_message_text(const GfxDraw *d, uint32_t rgb) {
	if (codbod_mission_hud &&
	    (codbod_hud_layout[CODBOD_OBJECTIVES].changed || codbod_hud_layout[CODBOD_WAVE].changed ||
	     codbod_hud_layout[CODBOD_INTEL].changed || codbod_hud_layout[CODBOD_NOTICES].changed)) {
		const int banner = codbod_hud_banner_element(d, rgb);
		if (banner >= 0) return codbod_hud_layout[banner].changed ? banner : -1;
		if (codbod_hud_notice(d, rgb)) return CODBOD_NOTICES;
	}
	if (rgb != 0xe6d5b8u && rgb != 0) return -1;
	if (codbod_hud_layout[CODBOD_STATUS].changed && codbod_hud_has_owner(CODBOD_STATUS) && codbod_hud_status_text(d)) return CODBOD_STATUS;
	/* The pickup string includes its control glyph and is drawn above the weapon symbol. */
	if (codbod_hud_layout[CODBOD_INTERACT].changed && codbod_hud_has_owner(CODBOD_INTERACT) && d->count >= 24 &&
	    codbod_hud_inside(d, 88, 872, 367, 408))
		return CODBOD_INTERACT;
	return -1;
}

/* Localized captions may span several atlas pages. Only the last run
 * reaches the right anchor, so classify by the original label band and
 * tint, including a single leading or trailing glyph. */
static int codbod_hud_weapon_caption(const GfxDraw *d, uint32_t rgb) {
	if (rgb != 0xe6d5b8u || !d->count || d->count % 6) return 0;
	/* The caption clip has a fixed origin even when a long localized
	 * name spans multiple font pages or extends beyond the preview. */
	if (d->vprog == CODBOD_GXP(0x8196cd40u, 0x8195da70u) && d->vuniforms &&
	    RD32(d->vuniforms + 12) == 0xbc6eeec0u && RD32(d->vuniforms + 28) == 0xbf169696u)
		return 1;
	/* Packed text has per-glyph matrices. Use the line centre so accents
	 * and descenders cannot split an otherwise contiguous caption. */
	float b[4];
	return codbod_hud_rect(d, b) && b[0] >= 475 && b[1] <= 965 &&
	       b[2] >= 421 && b[3] <= 471 && b[2] + b[3] >= 862 && b[2] + b[3] <= 924;
}

static int codbod_hud_packed_element(const GfxDraw *part, uint32_t rgb) {
	if (rgb == CODBOD_XP_TINT && codbod_hud_xp_bounds(part, rgb))
		return CODBOD_XP;
	if (codbod_hud_has_owner(CODBOD_AMMO) &&
	    codbod_hud_weapon_caption(part, rgb))
		return CODBOD_WEAPON_NAME;
	if (codbod_hud_story_ui || codbod_mission_hud) {
		if (codbod_hud_layout[CODBOD_TIMER].changed && codbod_hud_elapsed_text(part, rgb)) return CODBOD_TIMER;
		if (codbod_hud_layout[CODBOD_SUBTITLES].changed && codbod_hud_subtitle_text(part, rgb)) return CODBOD_SUBTITLES;
	}
	return codbod_hud_message_text(part, rgb);
}

static int codbod_hud_message_element(const GfxDraw *d) {
	const GfxTexture *t = &d->tex[0];
	if (codbod_hud_layout[CODBOD_AMMO_PROMPT].changed && codbod_hud_has_owner(CODBOD_AMMO) &&
	    codbod_hud_ammo_prompt_standalone(d)) return CODBOD_AMMO_PROMPT;
	/* TutorialScope is drawn without the minimap or crosshair. The native
	 * clip uses the same transform for its text and shadow. */
	uint32_t rgb;
	if (codbod_hud_layout[CODBOD_SCOPE_HINT].changed && d->vuniforms &&
	    d->count >= 90 && d->count <= 768 && d->count % 6 == 0 &&
	    codbod_hud_text_tint(d, &rgb) && (rgb == 0 || rgb == 0xffffffu) &&
	    RD32(d->vuniforms + 12) == 0xbf6eeeefu && RD32(d->vuniforms + 28) == 0x3f11e1e2u &&
	    codbod_hud_inside(d, 55, 905, 117, 194))
		return CODBOD_SCOPE_HINT;
	if (codbod_hud_layout[CODBOD_STATUS].changed || codbod_hud_layout[CODBOD_TIMER].changed)
		codbod_hud_note_hostiles_map(d);
	/* Known status and pickup sprites establish their own text ownership. */
	if ((codbod_hud_layout[codbod_hud_stars].changed || codbod_hud_layout[CODBOD_STATUS].changed) &&
	    codbod_hud_status_stars(d)) {
		codbod_note_owner(CODBOD_STATUS);
		return codbod_hud_layout[codbod_hud_stars].changed ? codbod_hud_stars : -1;
	}
	if (d->vprog == CODBOD_GXP(0x8196f260u, 0x8195ff90u) &&
	    d->fprog == CODBOD_GXP(0x819786b0u, 0x819693d0u) && t->data && t->format == 0x87000000u &&
	    t->width == 128 && t->height == 64 && d->count == 30 &&
	    codbod_hud_inside(d, 409, 551, 392, 468) &&
	    codbod_hud_pickup_texture(hash_bytes(G(t->data), 128 * 64))) {
		codbod_note_owner(CODBOD_INTERACT);
		codbod_qol_note(CODQ_INTERACT);
		return codbod_hud_layout[CODBOD_INTERACT].changed ? CODBOD_INTERACT : -1;
	}
	if (!codbod_hud_has_owner(CODBOD_STATUS) && !codbod_hud_has_owner(CODBOD_INTERACT)) return -1;

	return codbod_hud_text_tint(d, &rgb) ? codbod_hud_message_text(d, rgb) : -1;
}
