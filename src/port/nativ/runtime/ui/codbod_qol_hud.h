#ifndef CODBOD_QOL_HUD_H
#define CODBOD_QOL_HUD_H

#include <stdint.h>

#define CODBOD_QOL_POSTURE_KEY "codbod_qol_posture"
#define CODBOD_QOL_EQUIP_KEY "codbod_qol_equip"
#define CODBOD_QOL_WEAPON_KEY "codbod_qol_weapon"

enum { CODBOD_STANCE_GENERIC, CODBOD_STANCE_WOODS, CODBOD_STANCE_MASON, CODBOD_STANCE_CIA };

enum {
	CODQ_TACTICAL = 1u << 0, CODQ_LETHAL = 1u << 1, CODQ_KNIFE = 1u << 2,
	CODQ_STREAK = 1u << 3, CODQ_THROWBACK = 1u << 4, CODQ_NVG = 1u << 5,
	CODQ_MODULE = 1u << 6, CODQ_WEAPON = 1u << 7, CODQ_PLAYING = 1u << 8,
	CODQ_POSTURE_SHIFT = 9, CODQ_STEADY = 1u << 11,
	CODQ_STANCE_CHARACTER_SHIFT = 12, CODQ_INTERACT = 1u << 14, CODQ_NVG_ACTIVE = 1u << 15,
	CODQ_STANCE_ALPHA_SHIFT = 16, CODQ_INLINE_BREATH = 1u << 24
};

/* Present-only history. A repeated scanout can lose the entire overlay or
 * just one draw. Never feed these bits back to controls or haptics. */
enum { CODBOD_HUD_GAP_US = 100000 };
typedef struct {
	uint64_t until[12], pose_seen, inline_breath_until;
	uint32_t pose;
} CodBodBadgeHistory;
static inline uint32_t codbod_display_badges(CodBodBadgeHistory *history, uint32_t signals, uint64_t now_us) {
	const uint32_t visible = CODQ_LETHAL | CODQ_TACTICAL | CODQ_KNIFE | CODQ_STREAK |
		CODQ_THROWBACK | CODQ_NVG | CODQ_MODULE | CODQ_WEAPON | CODQ_STEADY | CODQ_PLAYING;
	uint32_t display = signals;
	for (unsigned i = 0; i < 12; ++i) {
		const uint32_t bit = 1u << i;
		if (!(visible & bit)) continue;
		if (signals & bit) history->until[i] = now_us + CODBOD_HUD_GAP_US;
		else if (now_us < history->until[i]) display |= bit;
	}
	const uint32_t pose_mask = (3u << CODQ_POSTURE_SHIFT) | (3u << CODQ_STANCE_CHARACTER_SHIFT);
	if (signals & (3u << CODQ_POSTURE_SHIFT)) {
		history->pose = signals & (pose_mask | (255u << CODQ_STANCE_ALPHA_SHIFT));
		history->pose_seen = now_us;
	} else if (history->pose && now_us - history->pose_seen < CODBOD_HUD_GAP_US) {
		const unsigned alpha = history->pose >> CODQ_STANCE_ALPHA_SHIFT;
		const unsigned fade = (unsigned)((now_us - history->pose_seen) * 255 / 160000);
		if (alpha > fade) display |= (history->pose & pose_mask) | ((alpha - fade) << CODQ_STANCE_ALPHA_SHIFT);
	}
	/* Only mask the display copy. The scope signal still drives input.
	 * Retain ownership across repeated presents, but allow a new standalone
	 * scope prompt immediately when the inline icon is absent. */
	if (signals & CODQ_INLINE_BREATH)
		history->inline_breath_until = now_us + CODBOD_HUD_GAP_US;
	else if (signals & CODQ_STEADY)
		history->inline_breath_until = 0;
	if (now_us < history->inline_breath_until) display &= ~CODQ_STEADY;
	return display & ~CODQ_INLINE_BREATH;
}

#ifdef __cplusplus
extern "C" {
#endif
uint32_t gfx_codbod_qol_signals(void);
void gfx_codbod_inline_breath(void);
int gfx_codbod_throwback_touch(int *x, int *y);
void gfx_codbod_qol_state(int posture, unsigned mission);
enum { CODBOD_WEAPONS_SAMPLE, CODBOD_WEAPONS_SWITCHED, CODBOD_WEAPONS_RESET };
void gfx_codbod_record_weapon_slots(unsigned first, unsigned second, unsigned active, int event);
void gfx_codbod_refresh_weapon_feedback(void);
uint32_t gfx_codbod_weapon_slots(void);
#ifdef __cplusplus
}
#endif

#endif
