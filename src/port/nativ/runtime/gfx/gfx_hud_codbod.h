#include "codbod_gxp_version.h"
/* CoD-BOD mission HUD draws in the 960 x 544 presentation pass.
 * Shared setting units are percentage points of the stock viewport axes. */
#include "codbod_hud_layout.h"
#include "codbod_canvas.h"
#include "gfx_hud_codbod_qol.h"
#include "cascade_bindings.h"

enum { CODBOD_HUD_FRAME = CODBOD_HUD_COUNT, CODBOD_HUD_SKIP, CODBOD_HUD_KNIFE_ONLY,
       CODBOD_HUD_AMMO_TEXT, CODBOD_HUD_MAGAZINE, CODBOD_HUD_RESERVE };
enum { CODBOD_COMPASS_SEAM = 31 };

static struct {
	int hidden, changed;
	float dx, dy, scale, cx, cy;
} codbod_hud_layout[CODBOD_HUD_COUNT];
static int codbod_hud_active = -1;
static int codbod_no_hud;
static int codbod_mission_hud;
static uint64_t codbod_hud_seen;
/* Keep layout attribution for dependent draws when the anchor is absent.
 * Require another live HUD anchor. Never replay previous vertices, values
 * or texture pointers, and never feed history into the lighting gate. */
static uint64_t codbod_owner_until[CODBOD_HUD_COUNT];
static void codbod_note_owner(unsigned element) {
	codbod_hud_seen |= UINT64_C(1) << element;
	codbod_owner_until[element] = plat_now_us() + CODBOD_HUD_GAP_US;
}

static int codbod_owner_visible(unsigned element) {
	if (codbod_hud_seen & (UINT64_C(1) << element)) return 1;
	return (codbod_mission_hud || codbod_hud_seen) && plat_now_us() < codbod_owner_until[element];
}
static int codbod_hud_split_map;
static int codbod_hud_messages_active;
static int codbod_hud_slot_lines;
static int codbod_hud_lethal_count_dx;
static float codbod_hud_xp_edge;
static int codbod_hud_weapon_name;
static int codbod_hud_stars = CODBOD_STATUS;

static int codbod_hud_has_owner(int element) {
	return codbod_mission_hud || codbod_owner_visible(element);
}

static void codbod_hud_read_layout(void) {
	const char *title = getenv("RECOMP_TITLE");
	codbod_hud_active = 0;
	if (!title || strcmp(title, "PCSB00232")) return;
	codbod_hud_slot_lines = settings_int(CODBOD_HUD_SLOT_LINES_KEY, 0) != 0;
	const char *xp_edge = getenv("RECOMP_CODBOD_XP_SOFT_EDGE");
	codbod_hud_xp_edge = !xp_edge || strcmp(xp_edge, "0") ? 0.18f / 0.82f : 0.0f;
	codbod_hud_active = 1;
	const char *no_hud = getenv("RECOMP_CODBOD_NO_HUD");
	codbod_no_hud = no_hud && !strcmp(no_hud, "1");
	if (codbod_no_hud) codbod_hud_slot_lines = 0;
	codbod_qol_equipment = settings_int(CODBOD_QOL_EQUIP_KEY, 1) != 0;
    /* Direct touch bindings use these same frame-bound presence signals even
     * when the player hides the optional keyboard/controller hint labels. */
    for (int source=0; source<3 && !codbod_qol_equipment; source++) {
        for (int action=CAS_TOUCH; action<CAS_DIR; action++) {
            char key[64], value[80];
            cascade_key(key,sizeof key,source,action);
            if (strcmp(settings_str(key,"none",value,sizeof value),"none")) { codbod_qol_equipment=1; break; }
        }
    }
	codbod_qol_weapon = settings_int(CODBOD_QOL_WEAPON_KEY, 1) != 0;
	codbod_qol_posture = settings_int(CODBOD_QOL_POSTURE_KEY, 1) != 0;
	codbod_hud_weapon_name = settings_has("codbod_hud_weapon_name") || settings_has("codbod_hud_weapon_name_x") ||
	                         settings_has("codbod_hud_weapon_name_y") || settings_has("codbod_hud_weapon_name_scale") ?
	                         CODBOD_WEAPON_NAME : CODBOD_AMMO;
	if (settings_has("codbod_hud_stars") || settings_has("codbod_hud_stars_x") ||
	    settings_has("codbod_hud_stars_y") || settings_has("codbod_hud_stars_scale"))
		codbod_hud_stars = CODBOD_STARS;
	codbod_hud_split_map = settings_has("codbod_hud_compass") || settings_has("codbod_hud_compass_x") ||
	                       settings_has("codbod_hud_compass_y") || settings_has("codbod_hud_compass_scale");
	for (int i = 0; i < CODBOD_HUD_COUNT; i++) {
		const CodBodHudWidget *widget = &codbod_hud_widgets[i];
		const float top = i == CODBOD_MAP && !codbod_hud_split_map ? 6.0f : (float)widget->top;
		char key[32];
		snprintf(key, sizeof key, "codbod_hud_%s", widget->id);
		codbod_hud_layout[i].hidden = codbod_no_hud || !settings_int(key, codbod_hud_default_visible(i));
		snprintf(key, sizeof key, "codbod_hud_%s_scale", widget->id);
		const float scale = codbod_hud_scale_factor((float)settings_float(key, i == CODBOD_INTERACT ? 70 : 100));
		codbod_hud_layout[i].scale = scale;
		codbod_hud_layout[i].cx = (widget->left + widget->right) * 0.5f;
		codbod_hud_layout[i].cy = (top + widget->bottom) * 0.5f;
		snprintf(key, sizeof key, "codbod_hud_%s_x", widget->id);
		codbod_hud_layout[i].dx = codbod_hud_offset((float)settings_float(key, 0), widget->left, widget->right, 960, scale);
		snprintf(key, sizeof key, "codbod_hud_%s_y", widget->id);
		codbod_hud_layout[i].dy = codbod_hud_offset((float)settings_float(key, 0), top, widget->bottom, 544, scale);
		codbod_hud_layout[i].changed = codbod_hud_layout[i].hidden || scale != 1 ||
		                               codbod_hud_layout[i].dx != 0 || codbod_hud_layout[i].dy != 0;
		if ((i >= CODBOD_COUNTDOWN && i <= CODBOD_STATUS) || i == CODBOD_AMMO_PROMPT ||
		    i == CODBOD_SCOPE_HINT || i == CODBOD_NOTICES || i == CODBOD_INTEL || i == CODBOD_STARS)
			codbod_hud_messages_active |= codbod_hud_layout[i].changed;
	}
}

/* Fingerprints of the exact BC3 blocks from the archive and capture. The map
 * art and blips may scroll, rotate or change asset, so bounds alone would
 * also select adjacent mission graphics. The campaign maps have one level. */
#define CODBOD_HUD_MAP_FRAME_HASH 0x15adb6d8707098c3ull
#define CODBOD_PLAYER_MAP_TEXTURE 0x81834697d2492261ull
#define CODBOD_OBJECTIVE_MAP_TEXTURE 0x0b73aeb453deef1aull

int gfx_codbod_map_frame(const GfxDraw *d) {
	const GfxTexture *t = &d->tex[0];
	return d->vprog == CODBOD_GXP(0x8196f110u, 0x8195fe40u) && d->fprog == CODBOD_GXP(0x819785c0u, 0x819692e0u) && t->data &&
	       t->width == 256 && t->height == 256 && t->format == 0x87000000u &&
	       ((t->u_mode >> 4) & 3) == 1 &&
	       hash_bytes(G(t->data), 256 * 256) == CODBOD_HUD_MAP_FRAME_HASH;
}

static int codbod_hud_map_texture(uint64_t hash) {
	switch (hash) {
	case CODBOD_HUD_MAP_FRAME_HASH: case 0x9f498975134b4058ull: /* Compass. */
	case CODBOD_PLAYER_MAP_TEXTURE: case CODBOD_OBJECTIVE_MAP_TEXTURE: /* Player and objective. */
	case 0xf4efdf6f4fce6b32ull: case 0xf89e0f4ac90564faull: case 0xd5a5729697e0784cull: /* Contact markers. */
	case 0x38890d401d89724dull: case 0xea7275d03997822bull: case 0xd40e01402211e522ull: /* Map overlays. */
	case 0x51b534d4782b6dd0ull: case 0xbd9820116519788aull: case 0x5ff038a4811f8bc5ull: case 0x25a8cb6d4c6063ddull:
	case 0xc032dfa635c7419aull: case 0x71325d41136f5172ull: case 0x6e723ef5a27e2b6eull: case 0x316b0236dfed6670ull:
	case 0xff5a14195432a330ull: case 0x27ff349f2bca8dfcull: /* Campaign map plates. */
	case 0x381aad16045a0c87ull: case 0xda6105848ca92c8dull: case 0xe26b723e6fa117a2ull:
	case 0xc7e2eced1b91432aull: case 0x302f715d7d3275e9ull: case 0xf401bde1dc2bf86full: /* Playable Hostiles plates. */
		return 1;
	default:
		return 0;
	}
}

/* Result order: left, right, top, bottom, in guest framebuffer coordinates. */
static int codbod_hud_rect(const GfxDraw *d, float rect[4]) {
	float b[6];
	if (!gfx_draw_clip_bounds(d, 64, b) || b[4] < 0.999f || b[5] > 1.001f) return 0;
	rect[0] = d->vp_xoff + b[0] * d->vp_xscale;
	rect[1] = d->vp_xoff + b[1] * d->vp_xscale;
	rect[2] = d->vp_yoff + b[3] * d->vp_yscale;
	rect[3] = d->vp_yoff + b[2] * d->vp_yscale;
	return 1;
}

static int codbod_hud_inside(const GfxDraw *d, float xlo, float xhi, float ylo, float yhi) {
	float b[4];
	return codbod_hud_rect(d, b) && b[0] >= xlo && b[1] <= xhi && b[2] >= ylo && b[3] <= yhi;
}

static int codbod_hud_stock_viewport(const GfxDraw *d) {
	return scene_target.width == 960 && scene_target.height == 544 &&
	       d->viewport_set && !d->viewport_disabled &&
	       d->vp_xoff == 480 && d->vp_yoff == 272 && d->vp_xscale == 480 && d->vp_yscale == -272;
}

static int codbod_hud_full_canvas(const GfxDraw *d) {
	return codbod_hud_stock_viewport(d) && d->clip_mode == 0x80000000u && !d->clip_xmin && !d->clip_ymin &&
	       d->clip_xmax == 959 && d->clip_ymax == 543;
}

static int codbod_hud_full_viewport(const GfxDraw *d) {
	return d->prim == 0 && codbod_hud_full_canvas(d);
}

static int codbod_hud_optical_mask(const GfxDraw *d) {
	const GfxTexture *t = &d->tex[0];
	/* The optics are two strips. The same texture also occurs in an invisible
	 * Scaleform triangle-list draw, which must keep its stock ordering. */
	if (d->count != 4 || d->prim != 0x0c000000u || !t->data ||
	    t->width != 256 || t->height != 512 || t->format != 0x87018000u ||
	    (t->u_mode & 0x30u) != 0x10u || !codbod_hud_full_canvas(d)) return -1;
	switch (hash_bytes(G(t->data), 256 * 512)) {
	case 0xd4c06c3cbab6125bull: return CODBOD_SCOPE;
	case 0x85d266a3d500661bull: return CODBOD_NVG_MASK;
	default: return -1;
	}
}

void window_codbod_touch_interaction_hint(void);
void window_codbod_streak_button_hint(void);

static int codbod_hud_targeting_map_rect(const float rect[4]) {
	return rect[0] >= 200 && rect[0] <= 250 && rect[1] >= 710 && rect[1] <= 760 &&
	       rect[2] >= -8 && rect[2] <= 42 && rect[3] >= 502 && rect[3] <= 552;
}

static int codbod_hud_targeting_map(const GfxDraw *d) {
	const GfxTexture *t = &d->tex[0];
	if (scene_target.width != 960 || scene_target.height != 544 || !d->viewport_set || d->viewport_disabled ||
	    d->prim != 0 || !d->indices || !t->data || t->width != 512 || t->height != 512 ||
	    t->format != 0x87000000u || (t->u_mode & 0x30u) != 0x10u)
		return 0;
	float rect[4];
	/* Mission_11 uses the same plate under both the radar and the interactive
	 * map. The targeting plate is centered and covers 512 x 512 HUD pixels. */
	return codbod_hud_rect(d, rect) && codbod_hud_targeting_map_rect(rect) &&
	       hash_bytes(G(t->data), 512 * 512) == 0x6e723ef5a27e2b6eull;
}

static int codbod_hud_waypoint_sprite(uint64_t hash, unsigned width, unsigned height,
                                    uint32_t vprog, uint32_t fprog, unsigned count) {
	return width == 32 && height == 32 && count == 30 && hash == 0x300978dfbe77e808ull &&
	       ((vprog == CODBOD_GXP(0x8196f110u, 0x8195fe40u) && fprog == CODBOD_GXP(0x819785c0u, 0x819692e0u)) ||
	        (vprog == CODBOD_GXP(0x81970540u, 0x81961270u) && fprog == CODBOD_GXP(0x81973b10u, 0x81964830u)));
}

/* The frame can persist during a button transition. Only an action icon
 * confirms that the left HUD slot offers a streak. */
static int codbod_hud_streak_sprite(uint64_t hash, unsigned width, unsigned height) {
	if (width != height) return 0;
	if (width == 256) return hash == 0xfce46cb03ba8d549ull || hash == 0x81bbcdb2007842f3ull;
	if (width != 128) return 0;
	switch (hash) {
	case 0x9dbdf495d7851567ull: case 0x232f3b884ad1996eull: case 0xda21e2431daae5ecull:
	case 0x81e786b888795d86ull: case 0x9b828993de6ac48aull: case 0x6664acb4c6a8d736ull:
	case 0x7ee6b469218588e1ull: case 0x48bb52db6e093bfdull:
		return 2;
	default:
		return 0;
	}
}

static int codbod_hud_streak_frame(const GfxDraw *d) {
	const GfxTexture *t = &d->tex[0];
	if (!t->data || (t->format & 0xff000000u) != 0x87000000u || t->width != 256 || t->height != 256 ||
	    !codbod_hud_stock_viewport(d)) return 0;
	/* Sample an opaque border block before hashing the whole BC3 skin. */
	const uint32_t border = RD32(t->data + 12288);
	return (border == 0xf24955fau || border == 0xf2491879u) &&
	       codbod_hud_streak_sprite(hash_bytes(G(t->data), 256 * 256), 256, 256) == 1;
}

#include "gfx_hud_codbod_messages.h"

static int codbod_hud_reticle_program(const GfxDraw *d) {
	return d->fprog == CODBOD_GXP(0x819787e0u, 0x81969500u) || d->fprog == CODBOD_GXP(0x819788d0u, 0x819695f0u);
}

static int codbod_hud_hitmarker_program(const GfxDraw *d) {
	return d->vprog == CODBOD_GXP(0x8196f260u, 0x8195ff90u) && d->fprog == CODBOD_GXP(0x819786b0u, 0x819693d0u);
}

static int codbod_hud_reticle_texture(uint64_t hash) {
	switch (hash) {
	case 0xca8c3dc6b5403387ull: case 0x5fd8837abf4fc84cull: case 0x293882359c321c7full: /* Crosshair. */
	case 0xdf2f41ad3a7fcd00ull: case 0x6234b36c0229e096ull: case 0xbe489f92d6ca445cull: /* Bouncing Betty. */
	case 0xf1054282dfd7c86full: case 0xadc5f4f8b212790full: case 0x93c5375022dbe53aull: /* Lethal. */
	case 0x253eefed189fe134ull: case 0x6026cb805561a6a4ull: case 0xd0fd53482106466cull: /* RPG. */
	case 0x2902f09c75740fd4ull: case 0x0a5b1080d25bad99ull: case 0x3752a8017dcb1402ull: /* Ballistic knife. */
	case 0x19695491303f1a5cull: case 0x57e25e648443a279ull: case 0x1b35ba607adeb5a0ull: /* Tomahawk. */
	case 0xbf3e4bda7ce78253ull: case 0xe943f17e703b2224ull: case 0x70582d1ce5ffee2bull: /* Tactical. */
		return 1;
	default:
		return 0;
	}
}

static int codbod_hud_grenade_sprite(uint64_t hash) {
	switch (hash) {
	case 0x53da29db57f5173bull: case 0xef408af6456d8b7dull: case 0xa0a8d62804da4a42ull:
	case 0xa0878eb1de68f2b2ull: case 0xb725307998a7b20full: case 0xa94597ffe8de4200ull:
		return 1;
	default:
		return 0;
	}
}

static int codbod_hud_clean_art(const GfxTexture *t) {
	if (codbod_hud_active < 0) codbod_hud_read_layout();
	if (!codbod_hud_active) return 0;
	const uint64_t hash = hash_bytes(G(t->data), (size_t)t->width * t->height);
	if (t->height != 128) {
		if (!settings_int(CODBOD_QOL_EQUIP_KEY, 1)) return 0;
		if (t->height == 64 && hash == 0x5ddf82d7c6e82b52ull) return CODBOD_ART_NVG;
		if (t->height == 32 && hash == 0xa35c606758a5df0full) return CODBOD_ART_MODULE;
		return 0;
	}
	if (hash == 0x2f42fd83ae20c64full) return CODBOD_ART_THROWBACK;
	if (codbod_hud_grenade_sprite(hash) || codbod_hud_streak_sprite(hash, 128, 128) == 2)
		return CODBOD_ART_CUTOUT;
	if (hash == 0xf05e3691bbc70953ull) return CODBOD_ART_EQUIPMENT;
	return 0;
}

static int codbod_hud_equipment_element(const GfxDraw *d, uint64_t hash) {
	switch (hash) {
	case 0x2de06bd76f6d9626ull: case 0x4377885ee617d050ull: /* Tactical frame. */
		return codbod_hud_slot_lines ? CODBOD_TACTICAL : CODBOD_HUD_SKIP;
	case 0xe7b91f4b0249b0f9ull: case 0xe52764824f4cfde3ull: /* Lethal frame. */
		return codbod_hud_slot_lines ? CODBOD_LETHAL : CODBOD_HUD_SKIP;
	case 0xb73f8a94308e9042ull: case 0xd900b651c24abc0cull: /* Touch-controls rail. */
		return codbod_hud_slot_lines ? CODBOD_RAIL : CODBOD_HUD_SKIP;
	case 0xda398b695cfe20f8ull: /* Pressed knife border with an empty center. */
		return codbod_hud_slot_lines ? CODBOD_KNIFE : CODBOD_HUD_SKIP;
	case 0xf05e3691bbc70953ull: /* Knife and border. */
		if (codbod_qol_equipment) codbod_qol_note(CODQ_KNIFE);
		return codbod_hud_slot_lines ? CODBOD_KNIFE : CODBOD_HUD_KNIFE_ONLY;
	default:
		break;
	}
	/* The same icon assets can be used in either slot. */
	if (!codbod_hud_grenade_sprite(hash)) return -1;
	if (codbod_hud_inside(d, 830, 962, 44, 175)) {
		if (codbod_qol_equipment) codbod_qol_note(CODQ_TACTICAL);
		return CODBOD_TACTICAL;
	}
	if (codbod_hud_inside(d, 830, 962, 160, 291)) {
		codbod_hud_lethal_count_dx = hash == 0xef408af6456d8b7dull ?
		                            CODBOD_HEAVY_GRENADE_COUNT_DX : CODBOD_LETHAL_GRENADE_COUNT_DX;
		if (codbod_qol_equipment) codbod_qol_note(CODQ_LETHAL);
		return CODBOD_LETHAL;
	}
	return -1;
}

static int codbod_hud_damage_overlay(const GfxDraw *d) {
	const GfxTexture *t = &d->tex[0];
	/* The blood vignette and spots are independent of the world grade and draw
	 * before the map. The directional arc uses the later Scaleform sprite. */
	if (d->count != 6 || !t->data || t->format != 0x87018000u || !d->vprog || !d->fprog)
		return 0;
	if (!((t->width == 256 && t->height == 512) || (t->width == t->height && (t->width == 64 || t->width == 128))))
		return 0;
	if (RD32(d->vprog + 8) != 391 || RD32(d->fprog + 8) != 244) return 0;
	uint32_t size;
	if (usse_content_hash(d->vprog, &size) != 0x8c75ecd0u || usse_content_hash(d->fprog, &size) != 0x1769c344u)
		return 0;
	switch (hash_bytes(G(t->data), (size_t)t->width * t->height)) {
	case 0x425629a17cbabc5bull: case 0x39ed6a670b8e3a8aull: case 0xfb821c3b98cd4cf2ull: /* Side layers. */
	case 0x199a8133ee6b9d8aull: case 0x94a4553e87b4aecfull: /* Spot layers. */
		return 1;
	default:
		return 0;
	}
}

static void codbod_hud_transform(GfxDraw *d, int element) {
	const float scale = codbod_hud_layout[element].scale;
	const float cx = codbod_hud_layout[element].cx, cy = codbod_hud_layout[element].cy;
	d->vp_xoff = cx + (d->vp_xoff - cx) * scale + codbod_hud_layout[element].dx;
	d->vp_yoff = cy + (d->vp_yoff - cy) * scale + codbod_hud_layout[element].dy;
	d->vp_xscale *= scale;
	d->vp_yscale *= scale;
}

enum { CODBOD_AMMO_MAX_GLYPHS = 6 };
typedef struct { unsigned count; int element; } CodBodAmmoRun;

static int codbod_hud_ammo_digit(const GfxDraw *glyph) {
	float rect[4];
	if (!codbod_hud_rect(glyph, rect) || rect[0] < 785 || rect[1] > 953 || rect[2] < 470 || rect[3] > 532)
		return -1;
	const float height = rect[3] - rect[2];
	if (height >= 34 && height <= 56 && rect[1] <= 899) return CODBOD_HUD_MAGAZINE;
	if (height >= 18 && height <= 32 && rect[0] >= 886 && rect[3] <= 509) return CODBOD_HUD_RESERVE;
	return -1;
}

static int codbod_hud_ammo_outline(const GfxDraw *d) {
	if (d->vprog == CODBOD_GXP(0x81970690u, 0x819613c0u) && d->fprog == CODBOD_GXP(0x81973bf0u, 0x81964910u)) return 1;
	/* Some HUD movies send the whole outlined count as a vector mesh. Its
	 * index list is not a sequence of the bitmap text renderer's quads. */
	if (!d->vprog || !d->fprog || RD32(d->vprog + 8) != 582 || RD32(d->fprog + 8) != 264) return 0;
	uint32_t size;
	return usse_content_hash(d->vprog, &size) == 0x8b4bf531u &&
	       usse_content_hash(d->fprog, &size) == 0xf336a547u;
}

static unsigned codbod_hud_ammo_runs(const GfxDraw *d, CodBodAmmoRun runs[CODBOD_AMMO_MAX_GLYPHS]) {
	if (codbod_hud_ammo_outline(d)) {
		runs[0] = (CodBodAmmoRun){d->count, CODBOD_HUD_MAGAZINE};
		return 1;
	}
	/* Scaleform can submit the small reserve and large magazine in one atlas
	 * draw. Confirm each six-index glyph before separating their transforms. */
	if (d->count % 6 || !d->count || d->count > 6 * CODBOD_AMMO_MAX_GLYPHS) return 0;
	unsigned n = 0;
	GfxDraw glyph = *d;
	glyph.count = 6;
	for (unsigned i = 0; i < d->count; i += 6) {
		glyph.indices = d->indices + i * (d->index_format ? 4 : 2);
		const int kind = codbod_hud_ammo_digit(&glyph);
		if (kind < 0) return 0;
		if (n && runs[n - 1].element == kind) runs[n - 1].count += 6;
		else runs[n++] = (CodBodAmmoRun){6, kind};
	}
	return n;
}

static int codbod_hud_ammo_vector_rect(const GfxDraw *d, float rect[4]) {
	/* Bound the complete tessellated number. Sampling a mesh can miss the
	 * last pixel of a round digit and shift it when its index count changes. */
	if (!d->count || d->count > 4096) return 0;
	static GfxBoundsJob *job;
	if (!job && !(job = gfx_bounds_job_new())) return 0;
	for (uint32_t start = 0; start < d->count; start += GFX_BOUNDS_MAX) {
		const uint32_t left = d->count - start;
		const GfxDraw part = codbod_hud_index_slice(d, start, left < GFX_BOUNDS_MAX ? left : GFX_BOUNDS_MAX);
		const int prepared = gfx_bounds_prepare(job, &part);
		if (!prepared) return 0;
		if (prepared == 1) gfx_bounds_run(job);
		float b[6];
		if (!gfx_bounds_result(job, b) || b[4] < 0.999f || b[5] > 1.001f) return 0;
		const float x0 = d->vp_xoff + b[0] * d->vp_xscale;
		const float x1 = d->vp_xoff + b[1] * d->vp_xscale;
		const float y0 = d->vp_yoff + b[3] * d->vp_yscale;
		const float y1 = d->vp_yoff + b[2] * d->vp_yscale;
		rect[0] = start ? fminf(rect[0], x0) : x0;
		rect[1] = start ? fmaxf(rect[1], x1) : x1;
		rect[2] = start ? fminf(rect[2], y0) : y0;
		rect[3] = start ? fmaxf(rect[3], y1) : y1;
	}
	return 1;
}

static int codbod_hud_glyph_ink_rect(const GfxDraw *d, float rect[4]) {
	int atlas[4];
	if (d->count != 6 || !codbod_hud_glyph_uv(d, 0, atlas)) return 0;
	const int width = atlas[2] - atlas[0], height = atlas[3] - atlas[1];
	if (width <= 0 || width > 64 || height <= 0 || height > 64) return 0;
	int left = atlas[2], top = atlas[3], right = atlas[0], bottom = atlas[1];
	int peak[66] = {0};
	for (int y = atlas[1]; y < atlas[3]; ++y) {
		const uint8_t *row = G(d->tex[0].data + (uint32_t)y * 1024u);
		for (int x = atlas[0]; x < atlas[2]; ++x) {
			int *alpha = &peak[1 + y - atlas[1]];
			if (row[x] > *alpha) *alpha = row[x];
			if (row[x] < 128) continue;
			if (x < left) left = x;
			if (y < top) top = y;
			if (x + 1 > right) right = x + 1;
			if (y + 1 > bottom) bottom = y + 1;
		}
	}
	if (right <= left || bottom <= top) return 0;
	const float sx = (rect[1] - rect[0]) / width, sy = (rect[3] - rect[2]) / height;
	rect[1] = rect[0] + (right - atlas[0]) * sx;
	rect[0] += (left - atlas[0]) * sx;
	/* Interpolate the half-coverage edge. Rounded and flat glyphs do not
	 * reach 50% coverage at the same fraction of their outer texels. */
	const int a = top - atlas[1] + 1, b = bottom - atlas[1];
	const float upper = a - 0.5f - (peak[a] - 127.5f) / (peak[a] - peak[a-1]);
	const float lower = b - 0.5f + (peak[b] - 127.5f) / (peak[b] - peak[b+1]);
	rect[3] = rect[2] + lower * sy;
	rect[2] += upper * sy;
	return 1;
}

static void codbod_hud_ammo_place(GfxDraw *d, int reserve, int vector) {
	float rect[4];
	if (!((vector && codbod_hud_ammo_vector_rect(d, rect)) || codbod_hud_rect(d, rect)))
		return;
	const float authored_center = (rect[0] + rect[1]) * 0.5f;
	const int measured = vector || codbod_hud_glyph_ink_rect(d, rect);
	/* The outlined mesh includes a one-unit fringe at both vertical
	 * extremes. Match its visible cap and baseline to the atlas ink. */
	if (vector && rect[3] - rect[2] > 30.0f) {
		rect[2] += 1.0f;
		rect[3] -= 1.0f;
	}
	const float width = rect[1] - rect[0], height = rect[3] - rect[2];
	const float center = (rect[0] + rect[1]) * 0.5f;
	const float origin = reserve ? 896.2f : 868.5f;
	const float pitch = reserve ? 14.4f : -28.5f;
	const long place = lroundf((authored_center - origin) / pitch);
	const int full_number = vector && width > 34;
	const float offset = full_number ? 881.0f - rect[1] : origin + place * pitch - center;
	if ((full_number || (place >= 0 && place <= 2)) && fabsf(offset) <= (reserve ? 6.0f : 9.0f))
		d->vp_xoff += offset;
	/* Snap the magazine once, then use its cap for both sizes. Rounding
	 * two baselines independently can lift the reserve by two pixels at
	 * 69% HUD scale. Undo the HUD transform applied by the caller. */
	const float cy = codbod_hud_layout[CODBOD_AMMO].cy;
	const float sy = scene_sy > 0 ? scene_sy : 1;
	const float pixels = codbod_hud_layout[CODBOD_AMMO].scale * sy;
	const float pivot = (cy + codbod_hud_layout[CODBOD_AMMO].dy) * sy;
	const float large = roundf(44.25f * pixels);
	const float cap = roundf(pivot + (523.0f - cy) * pixels) - large;
	const float rows = reserve ? roundf(23.0f * pixels) : large;
	const float baseline = cy + (cap + rows - pivot) / pixels;
	const float target = rows / pixels;
	const float scale = measured && height > (reserve ? 11.0f : 28.0f) ? target / height : 1.0f;
	d->vp_yoff = baseline + (d->vp_yoff - rect[3]) * scale;
	d->vp_yscale *= scale;
}

static int codbod_hud_knife_crop(GfxDraw *d) {
	/* The knife and its two bars share a texture. Keep the native band with just the knife,
	 * using the same projected coordinates as the moved and scaled sprite. */
	if (codbod_hud_layout[CODBOD_KNIFE].hidden) return 0;
	codbod_hud_transform(d, CODBOD_KNIFE);
	const float top = d->vp_yoff + d->vp_yscale * (272.0f - 308.0f) / 272.0f;
	const float bottom = d->vp_yoff + d->vp_yscale * (272.0f - 386.0f) / 272.0f;
	const int lo = (int)fmaxf((float)d->clip_ymin, ceilf(top));
	const int hi = (int)fminf((float)d->clip_ymax, ceilf(bottom) - 1);
	if (lo > hi) return 0;
	d->clip_ymin = (uint32_t)lo;
	d->clip_ymax = (uint32_t)hi;
	return 1;
}

/* The minimap background also paints the compass bezel. Cut the shared
 * sprite only for an explicitly independent layout, after each viewport has
 * been transformed. Its two stencil masks are separate game draws. */
static int codbod_hud_frame_half(GfxDraw *d, int element) {
	if (codbod_hud_layout[element].hidden) return 0;
	codbod_hud_transform(d, element);
	const int seam = (int)lroundf(d->vp_yoff + d->vp_yscale * (272.0f - CODBOD_COMPASS_SEAM) / 272.0f);
	if (element == CODBOD_COMPASS) {
		if (seam <= 0) return 0;
		if (seam < 544) d->clip_ymax = (uint32_t)(seam - 1);
	} else {
		if (seam >= 544) return 0;
		if (seam > 0) d->clip_ymin = (uint32_t)seam;
	}
	return 1;
}

static int codbod_classify_hud_element(const GfxDraw *d, int *x_shift) {
	if (codbod_hud_active < 0) codbod_hud_read_layout();
	if (!codbod_hud_active) return -1;
	if (codbod_hud_targeting_map(d)) {
		window_codbod_touch_interaction_hint();
		return -1;
	}
	if (d->prim == 0x0c000000u) {
		const int mask = codbod_hud_optical_mask(d);
		if (mask == CODBOD_SCOPE) codbod_qol_note(CODQ_STEADY);
		if (mask == CODBOD_NVG_MASK) codbod_qol_note(CODQ_NVG_ACTIVE);
		if (mask >= 0 && codbod_hud_layout[mask].changed) return mask;
	}
	/* The rollover can extend past its button or draw as a separate strip. */
	if (codbod_hud_streak_frame(d)) {
		if (!codbod_hud_slot_lines) return CODBOD_HUD_SKIP;
		return codbod_hud_layout[CODBOD_STREAK_BUTTON].changed ? CODBOD_STREAK_BUTTON : -1;
	}
	if (!codbod_hud_full_viewport(d)) return -1;
	codbod_hud_note_interaction(d);
	if (codbod_hud_layout[CODBOD_TIMER].changed || codbod_hud_layout[CODBOD_COUNTDOWN].changed ||
	    codbod_hud_layout[CODBOD_SUBTITLES].changed) {
		const int text = codbod_hud_early_text_element(d);
		if (text >= 0) return text;
	}
	if (codbod_hud_layout[CODBOD_DAMAGE].changed && codbod_hud_damage_overlay(d)) return CODBOD_DAMAGE;
	if (codbod_hud_xp_text(d)) return CODBOD_XP;
	if (codbod_hud_messages_active || codbod_hud_layout[CODBOD_TIMER].changed || d->vprog == CODBOD_GXP(0x8196f260u, 0x8195ff90u)) {
		const int message = codbod_hud_message_element(d);
		if (message >= 0) return message;
	}
	const GfxTexture *t = &d->tex[0];
	const int compass_id = codbod_hud_split_map ? CODBOD_COMPASS : CODBOD_MAP;
	const int map = codbod_hud_layout[CODBOD_MAP].changed, compass = codbod_hud_layout[compass_id].changed;
	if (t->data && t->format == 0x87000000u && ((t->u_mode >> 4) & 3) == 1 &&
	    t->width % 4 == 0 && t->height % 4 == 0 && t->width && t->height && t->width <= 512 && t->height <= 512) {
		const int anchor = !codbod_mission_hud && t->width == 256 && t->height == 256 &&
		                   d->vprog == CODBOD_GXP(0x8196f110u, 0x8195fe40u) && d->fprog == CODBOD_GXP(0x819785c0u, 0x819692e0u);
		const int ammo = d->vprog == CODBOD_GXP(0x8196f110u, 0x8195fe40u) && d->fprog == CODBOD_GXP(0x819785c0u, 0x819692e0u) &&
		                 ((t->width == 256 && t->height == 128) || (t->width == 128 && t->height == 32));
		const int map_program = (map || compass) &&
		                        (d->fprog == CODBOD_GXP(0x819785c0u, 0x819692e0u) || d->fprog == CODBOD_GXP(0x8197c330u, 0x8196d050u) || d->fprog == CODBOD_GXP(0x8197c410u, 0x8196d130u) ||
		                         d->fprog == CODBOD_GXP(0x819786b0u, 0x819693d0u) || d->fprog == CODBOD_GXP(0x819787e0u, 0x81969500u) || d->fprog == CODBOD_GXP(0x819788d0u, 0x819695f0u));
		const int equipment_size = (t->height == 128 && (t->width == 128 || t->width == 256)) ||
		                           (t->height == 512 && t->width == 64);
		const int equipment_program = equipment_size &&
		                              d->vprog == CODBOD_GXP(0x8196f110u, 0x8195fe40u) && d->fprog == CODBOD_GXP(0x819785c0u, 0x819692e0u);
		const int reticle = codbod_hud_layout[CODBOD_RETICLE].changed && codbod_hud_reticle_program(d);
		const int hitmarker = codbod_hud_layout[CODBOD_HITMARKER].changed && codbod_hud_hitmarker_program(d);
		const int damage_arc = codbod_hud_layout[CODBOD_DAMAGE_DIRECTION].changed && t->width == 64 && t->height == 256 && d->count == 30 &&
		                       d->vprog == CODBOD_GXP(0x8196f110u, 0x8195fe40u) && d->fprog == CODBOD_GXP(0x819785c0u, 0x819692e0u);
		const int throwback = t->width == 128 && t->height == 128;
		const int grenade_threat = codbod_hud_layout[CODBOD_GRENADE_THREAT].changed && t->width == 64 && t->height == 64;
		const int waypoint = codbod_hud_layout[CODBOD_WAYPOINT].changed && t->width == 32 && t->height == 32 && d->count == 30;
		const int night_vision = (codbod_hud_layout[CODBOD_NVG].changed || codbod_qol_equipment) &&
		                         t->width == 128 && t->height == 64 &&
		                         d->count == 30 && d->vprog == CODBOD_GXP(0x8196f110u, 0x8195fe40u) && d->fprog == CODBOD_GXP(0x819785c0u, 0x819692e0u) &&
		                         codbod_hud_inside(d, 780, 920, 0, 72);
		const int streak = t->width == 128 && t->height == 128 &&
		                   d->count >= 6 && d->count <= 60 && codbod_hud_inside(d, -45, 205, 217, 439);
		if (!anchor && !ammo && !equipment_program && !reticle && !hitmarker && !damage_arc && !throwback &&
		    !waypoint && !grenade_threat && !night_vision && !streak &&
		    !(map_program && codbod_mission_hud))
			return -1;
		const uint64_t hash = hash_bytes(G(t->data), (size_t)t->width * t->height);
		if (throwback && hash == 0x2f42fd83ae20c64full) {
			/* Touch uses the authored quad before any HUD move or resize.
			 * Native touch coordinates are twice the framebuffer coordinates. */
			float rect[4];
			if (codbod_hud_rect(d, rect)) {
				const long x = lroundf(rect[0] + rect[1]), y = lroundf(rect[2] + rect[3]);
				if (x > 0 && x < 1920 && y > 0 && y < 1088)
					codbod_qol_note_touch(CODQ_PLAYING | CODQ_THROWBACK, ((uint32_t)y << 16) | (uint32_t)x);
			}
			return codbod_hud_layout[CODBOD_THROWBACK].changed ? CODBOD_THROWBACK : -1;
		}
		if (waypoint && codbod_hud_waypoint_sprite(hash, t->width, t->height, d->vprog, d->fprog, d->count))
			return CODBOD_WAYPOINT;
		if (grenade_threat && (hash == 0xa07a07ceddebb0c1ull || hash == 0xe14b5132f0aecf6bull))
			return CODBOD_GRENADE_THREAT;
		if (night_vision && hash == 0x5ddf82d7c6e82b52ull) {
			if (codbod_qol_equipment) codbod_qol_note(CODQ_NVG);
			return codbod_hud_layout[CODBOD_NVG].changed ? CODBOD_NVG : -1;
		}
		if (streak && codbod_hud_streak_sprite(hash, 128, 128) == 2) {
			codbod_note_owner(CODBOD_STREAK_BUTTON);
			window_codbod_streak_button_hint();
			if (codbod_qol_equipment) codbod_qol_note(CODQ_STREAK);
			*x_shift = CODBOD_STREAK_ART_DX;
			return CODBOD_STREAK_BUTTON;
		}
		if (anchor && hash == CODBOD_HUD_MAP_FRAME_HASH && codbod_hud_inside(d, -40, 220, -18, 242)) {
			codbod_mission_hud = 1;
			codbod_qol_note(CODQ_PLAYING);
			if (codbod_hud_split_map && (map || compass)) return CODBOD_HUD_FRAME;
			return map ? CODBOD_MAP : -1;
		}
		/* These dedicated assets identify their own element, including scenes without the map.
		 * Keep minimap ownership separate because it also gates the scripted lighting. */
		if (ammo && hash == 0xa35c606758a5df0full) {
			/* The selector glyph and grenade cartridge share this plate. Its
			 * count follows in a separate atlas draw above the weapon caption. */
			codbod_note_owner(CODBOD_LAUNCHER_AMMO);
			if (codbod_qol_equipment) codbod_qol_note(CODQ_MODULE);
			return codbod_hud_layout[CODBOD_LAUNCHER_AMMO].changed ? CODBOD_LAUNCHER_AMMO : -1;
		}
		if (ammo && hash == 0x7da3e8f9dcb6fa8dull) {
			codbod_note_owner(CODBOD_AMMO);
			codbod_qol_note(CODQ_PLAYING | (codbod_qol_weapon ? CODQ_WEAPON : 0));
			return codbod_hud_layout[CODBOD_AMMO].changed ? CODBOD_AMMO : -1;
		}
		if (reticle && codbod_hud_reticle_texture(hash)) return CODBOD_RETICLE;
		if (hitmarker && hash == 0x6a4d10759921c58cull) return CODBOD_HITMARKER;
		if (damage_arc && hash == 0xae24ca715e32855cull) return CODBOD_DAMAGE_DIRECTION;
		if (equipment_program) {
			const int element = codbod_hud_equipment_element(d, hash);
			if (element == CODBOD_HUD_SKIP || element == CODBOD_HUD_KNIFE_ONLY) return element;
			if (element >= 0) {
				codbod_note_owner(element);
				if (codbod_hud_layout[element].changed) return element;
			}
		}
		if (!map_program || !codbod_mission_hud) return -1;
		if (d->fprog == CODBOD_GXP(0x8197c330u, 0x8196d050u) && hash == CODBOD_HUD_MAP_FRAME_HASH) {
			/* The fullscreen stencil reset uses the map texture as a placeholder.
			 * Keep that draw. Move just the bounded stencil mask. */
			return map && codbod_hud_inside(d, 8, 172, 31, 194) ? CODBOD_MAP : -1;
		}
		if (d->fprog == CODBOD_GXP(0x8197c330u, 0x8196d050u)) {
			/* The bounded compass stamp retains either icon binding. */
			const int objective = hash == CODBOD_OBJECTIVE_MAP_TEXTURE && d->vprog == CODBOD_GXP(0x8196ffa0u, 0x81960cd0u) &&
			                      d->count == 6 && d->fp_disabled;
			const int stamp = hash == CODBOD_PLAYER_MAP_TEXTURE || objective;
			return compass && stamp && codbod_hud_inside(d, 8, 172, 8, 31) ? compass_id : -1;
		}
		if (d->fprog == CODBOD_GXP(0x8197c410u, 0x8196d130u) || hash == 0x9f498975134b4058ull)
			return compass ? compass_id : -1;
		return map && codbod_hud_map_texture(hash) ? CODBOD_MAP : -1;
	}
	if (t->format != 0x7000u || t->width != 1024 || t->height != 1024)
		return -1;
	if (d->indices && codbod_hud_has_owner(CODBOD_AMMO)) {
		if (codbod_hud_ammo_outline(d) && codbod_hud_inside(d, 785, 899, 470, 532))
			return CODBOD_HUD_AMMO_TEXT;
		if (codbod_hud_text_program(d) && d->count && d->count % 6 == 0 && d->count <= 6 * CODBOD_AMMO_MAX_GLYPHS &&
		    codbod_hud_inside(d, 785, 953, 470, 532))
			return CODBOD_HUD_AMMO_TEXT;
		if (codbod_hud_text_program(d)) {
			uint32_t rgb;
			if (codbod_hud_text_tint(d, &rgb) && codbod_hud_weapon_caption(d, rgb))
				return CODBOD_WEAPON_NAME;
		}
		/* The reserve becomes a separate plain atlas draw during some low-ammo
		 * and reload frames. It must still move with the ammunition group. */
		if (d->count <= 36 && d->count % 6 == 0 &&
		    d->vprog == CODBOD_GXP(0x8196cd40u, 0x8195da70u) && d->fprog == CODBOD_GXP(0x8197bf30u, 0x8196cc50u) && codbod_hud_inside(d, 886, 953, 473, 509))
			return CODBOD_HUD_RESERVE;
	}
	if (codbod_hud_text_program(d) && d->count && d->count <= 12 && d->count % 6 == 0 &&
	    codbod_owner_visible(CODBOD_STREAK_BUTTON) &&
	    codbod_hud_inside(d, 122, 159, 338, 386)) {
		*x_shift = CODBOD_STREAK_COUNT_DX;
		return CODBOD_STREAK_BUTTON;
	}
	if (d->vprog == CODBOD_GXP(0x8196cd40u, 0x8195da70u) && d->fprog == CODBOD_GXP(0x8197bf30u, 0x8196cc50u) && d->count == 6) {
		if (codbod_hud_layout[CODBOD_LAUNCHER_AMMO].changed && codbod_owner_visible(CODBOD_LAUNCHER_AMMO) &&
		    codbod_hud_inside(d, 897, 926, 406, 431)) return CODBOD_LAUNCHER_AMMO;
		if (codbod_owner_visible(CODBOD_TACTICAL) &&
		    codbod_hud_inside(d, 888, 940, 109, 142)) {
			*x_shift = CODBOD_GRENADE_COUNT_DX;
			return CODBOD_TACTICAL;
		}
		if (codbod_owner_visible(CODBOD_LETHAL) &&
		    codbod_hud_inside(d, 888, 940, 223, 257)) {
			*x_shift = codbod_hud_lethal_count_dx;
			return CODBOD_LETHAL;
		}
	}
	return -1;
}

/* During the opening sequence the clock can be the first HUD signal.
 * The localized caption is right-aligned, and the digits use a wider
 * Japanese font. Scaleform can batch the clock with other text. */
static int codbod_no_hud_clock_batch(const GfxDraw *d) {
	if (codbod_hud_hostiles || d->prim != 0 || d->count < 24 ||
	    d->count > 768 || d->count % 6) return 0;
	const GfxAttr *color = codbod_hud_text_color(d);
	if (!color) return 0;
	for (uint32_t first = 0; first < d->count;) {
		const uint32_t rgb = codbod_hud_vertex_tint(d, color, first);
		uint32_t end = first + 6;
		while (end < d->count && codbod_hud_vertex_tint(d, color, end) == rgb) end += 6;
		const GfxDraw part = codbod_hud_index_slice(d, first, end - first);
		uint32_t offset;
		/* The red halo can precede the digits and straddle y=4 by a
		 * fraction of a pixel. Keep this tolerance local to No HUD. */
		if (rgb == 0x0000ffu && part.count == CODBOD_CLOCK_INDICES &&
		    codbod_hud_inside(&part, 370, 590, 2, 80)) return 1;
		if (codbod_hud_packed_clock(&part, rgb, &offset)) return 1;
		float b[4];
		if ((rgb == 0xe6d5b8u || rgb == 0) && part.count >= 24 && part.count <= 144 &&
		    codbod_hud_rect(&part, b) && b[2] >= 451 && b[3] <= 486 &&
		    ((b[0] >= 4 && b[0] <= 115 && b[1] >= 140 && b[1] <= 155) ||
		     (b[0] >= 150 && b[0] <= 165 && b[1] >= 183 && b[1] <= 218 && part.count == 30)))
			return 1;
		first = end;
	}
	return 0;
}

static int codbod_hud_element(const GfxDraw *d, int *x_shift) {
	/* Keep touch, posture, input and lighting signals even when nothing is drawn. */
	const int element = codbod_classify_hud_element(d, x_shift);
	if (!codbod_no_hud) return element;
	if (element >= 0) return CODBOD_HUD_SKIP;
	/* Unassigned text and icons share the mission Scaleform canvas. Do not
	 * discard unrelated 3D or post-processing passes, or frontend scenes. */
	if (!codbod_hud_stock_viewport(d)) return element;
	if (codbod_hud_text_program(d)) {
		if (codbod_mission_hud || codbod_hud_seen || codbod_hud_story_ui)
			return CODBOD_HUD_SKIP;
		if (codbod_no_hud_clock_batch(d)) {
			codbod_hud_story_ui = 1;
			return CODBOD_HUD_SKIP;
		}
	}
	if ((codbod_mission_hud || codbod_hud_seen) && usse_scaleform_canvas(usse_get(d->vprog)))
		return CODBOD_HUD_SKIP;
	return element;
}
