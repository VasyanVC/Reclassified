#ifndef NATIV_CODBOD_HUD_LAYOUT_H
#define NATIV_CODBOD_HUD_LAYOUT_H

#include <math.h>

enum CodBodHudElement {
	CODBOD_MAP, CODBOD_AMMO, CODBOD_TIMER, CODBOD_COMPASS,
	CODBOD_TACTICAL, CODBOD_LETHAL, CODBOD_KNIFE, CODBOD_RAIL,
	CODBOD_RETICLE, CODBOD_HITMARKER, CODBOD_DAMAGE, CODBOD_DAMAGE_DIRECTION,
	CODBOD_COUNTDOWN, CODBOD_XP, CODBOD_OBJECTIVES, CODBOD_WAVE,
	CODBOD_INTERACT, CODBOD_SUBTITLES, CODBOD_STATUS, CODBOD_THROWBACK,
	CODBOD_STREAK_BUTTON, CODBOD_GRENADE_THREAT, CODBOD_WAYPOINT, CODBOD_NVG,
	CODBOD_SCOPE, CODBOD_AMMO_PROMPT, CODBOD_SCOPE_HINT, CODBOD_INTEL, CODBOD_LAUNCHER_AMMO,
	CODBOD_WEAPON_NAME, CODBOD_NVG_MASK,
	CODBOD_POSTURE, CODBOD_TACTICAL_KEY, CODBOD_LETHAL_KEY, CODBOD_KNIFE_KEY, CODBOD_STREAK_KEY,
	CODBOD_THROWBACK_KEY, CODBOD_NVG_KEY, CODBOD_MODULE_KEY, CODBOD_WEAPON_KEY, CODBOD_STEADY_KEY, CODBOD_STARS, CODBOD_WEAPON_SLOTS, CODBOD_NOTICES,
	CODBOD_HUD_COUNT
};

typedef struct {
	const char *id, *label, *caption;
	int left, right, top, bottom;
} CodBodHudWidget;

/* Bounds describe the launcher preview and the pivot, in native HUD pixels. */
static const CodBodHudWidget codbod_hud_widgets[CODBOD_HUD_COUNT] = {
	{"minimap",    "Minimap",              "Map",        8, 172,  31, 194},
	{"ammo",       "Ammunition",           "Ammo",     788, 952, 461, 530},
	{"timer",      "Mission timer",        "Timer",     58, 201, 454, 483},
	{"compass",    "Compass",              "Compass",    8, 172,   6,  31},
	{"tactical",   "Tactical grenades",    "Tactical", 816, 960,  54, 170},
	{"lethal",     "Lethal grenades",      "Grenades", 828, 960, 166, 285},
	{"knife",      "Knife",                "Knife",    832, 960, 289, 402},
	{"rail",       "Side frame",           "Frame",    806, 832,  92, 419},
	{"reticle",    "Crosshair",            "Aim",      433, 527, 225, 319},
	{"hitmarker",  "Hit marker",           "Hit",      447, 513, 239, 305},
	{"damage",     "Blood overlay",        "Blood",      0, 960,   0, 544},
	{"direction",  "Damage direction",     "Damage",   230, 730,  22, 522},
	{"countdown",  "Countdown",            "Clock",    375, 585,   7,  76},
	{"xp",         "Floating points",      "Points",   400, 560, 152, 267},
	{"objectives", "Mission objectives",   "Goals",    220, 740,  55, 131},
	{"wave",       "Wave announcement",    "Wave",     310, 650,  55, 131},
	{"interact",   "Pickup and interaction",   "Prompt",   252, 708, 367, 455},
	{"subtitles",  "Subtitles",            "Subs",     160, 800, 447, 480},
	{"status",     "Mission status",       "Status",     8, 236, 393, 505},
	{"throwback",  "Throw-back grenade",   "Throw back", 701, 829, 179, 307},
	{"streak_button", "Killstreak button", "Streak",    0, 169, 268, 390},
	{"grenade_threat", "Grenade danger",  "Danger",    0, 960,   0, 544},
	{"waypoint", "World waypoint",       "Waypoint", 440, 520, 232, 312},
	{"night_vision", "Night vision control", "Night vision", 785, 860, 17, 54},
	{"scope_overlay", "Optical scope", "Scope", 0, 960, 0, 544},
	{"ammo_prompt", "Ammunition warning", "Ammo warning", 375, 585, 330, 365},
	{"scope_hint", "Steady aim tutorial", "Steady aim", 64, 896, 117, 194},
	{"intel", "Intelligence notice", "Intel", 210, 750, 8, 143},
	{"launcher_ammo", "Underbarrel ammunition", "Underbarrel", 820, 950, 403, 437},
	{"weapon_name", "Weapon name", "Weapon name", 560, 959, 430, 463},
	{"nvg_mask", "Night vision mask", "NVG mask", 0, 960, 0, 544},
	{"posture", "Player posture", "Posture", 20, 76, 496, 538},
	{"tactical_key", "Tactical grenade binding", "Tactical key", 712, 828, 106, 126},
	{"lethal_key", "Lethal grenade binding", "Grenade key", 712, 828, 216, 236},
	{"knife_key", "Knife binding", "Knife key", 712, 828, 337, 357},
	{"streak_key", "Killstreak binding", "Streak key", 20, 170, 399, 419},
	{"throwback_key", "Throw-back grenade binding", "Throw-back key", 550, 690, 225, 245},
	{"nvg_key", "Night vision binding", "NVG key", 679, 780, 23, 43},
	{"module_key", "Underbarrel selector binding", "Module key", 663, 819, 404, 424},
	{"weapon_key", "Weapon switch binding", "Weapon key", 650, 774, 472, 492},
	{"steady_key", "Steady aim binding", "Steady aim key", 380, 580, 188, 208},
	/* Use the legacy status pivot so existing layouts can split without drift. */
	{"stars", "Stars", "Stars", 8, 236, 393, 505},
	{"weapon_slots", "Weapon slots", "Weapon slots", 502, 596, 489, 541},
	{"notices", "Hints and notifications", "Notices", 140, 820, 85, 205},
};

/* The edge nearest the native artwork, in stock HUD pixels. The button
 * grows away from this edge when a binding uses a two-key gesture. */
typedef struct { int owner, x, y, alignment; } CodBodHudAnchor;
static const CodBodHudAnchor codbod_hud_prompt_anchors[] = {
	{CODBOD_TACTICAL, 838, 116, 1},
	{CODBOD_LETHAL, 837, 226, 1},
	{CODBOD_KNIFE, 889, 382, 0},
	{CODBOD_STREAK_BUTTON, 39, 337, 1},
	{CODBOD_THROWBACK, 765, 300, 0},
	{CODBOD_NVG, 810, 35, 1},
	{CODBOD_LAUNCHER_AMMO, 844, 420, 1},
	{CODBOD_AMMO, 813, 492, 1},
	{CODBOD_SCOPE_HINT, 630, 179, -1},
};

enum {
	CODBOD_GRENADE_COUNT_DX = -8, CODBOD_LETHAL_GRENADE_COUNT_DX = 5,
	CODBOD_HEAVY_GRENADE_COUNT_DX = 6,
	CODBOD_STREAK_ART_DX = -6, CODBOD_STREAK_COUNT_DX = 11
};
/* The icon occupies only the middle of its 20-pixel texture. */
enum { CODBOD_POSTURE_KEY_X = -5, CODBOD_POSTURE_KEY_OFFSET = 42, CODBOD_POSTURE_KEY_HALF_HEIGHT = 8 };
enum { CODBOD_WEAPON_SLOTS_KEY_X = 20 };

enum { CODBOD_HUD_MIN_SCALE = 50, CODBOD_HUD_MAX_SCALE = 150 };

#define CODBOD_HUD_SLOT_LINES_KEY "codbod_hud_slot_lines"

static inline int codbod_hud_default_visible(int element) {
	return element != CODBOD_RAIL;
}

static inline float codbod_hud_scale_factor(float percent) {
	return isfinite(percent) ? fminf(CODBOD_HUD_MAX_SCALE, fmaxf(CODBOD_HUD_MIN_SCALE, percent)) / 100 : 1;
}

static inline void codbod_hud_offset_limits(float lo, float hi, float extent, float scale, float *min, float *max) {
	const float center = 0.5f * (lo + hi);
	const float radius = 0.5f * (hi - lo) * scale;
	const float low = radius - center, high = extent - radius - center;
	*min = fminf(low, high);
	*max = fmaxf(low, high);
	if (lo == 0 && hi == extent) {
		/* Fullscreen effects pan inside the same scissor, including at stock size. */
		*min = fminf(*min, -extent * 0.25f);
		*max = fmaxf(*max, extent * 0.25f);
	}
}

static inline float codbod_hud_offset(float percent, float lo, float hi, float extent, float scale) {
	float min, max;
	codbod_hud_offset_limits(lo, hi, extent, scale, &min, &max);
	const float pixels = isfinite(percent) ? roundf(percent * (extent / 100)) : 0;
	return fminf(max, fmaxf(min, pixels));
}

#endif
