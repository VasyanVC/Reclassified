#ifndef CODBOD_STANCE_FEEDBACK_H
#define CODBOD_STANCE_FEEDBACK_H

#include "codbod_qol_hud.h"

typedef struct {
	uint64_t last_play_ms, until_ms;
	unsigned mission, pose;
} CodBodStanceFeedback;

static inline unsigned codbod_stance_skin(unsigned mission) {
	switch (mission) {
	case 1: case 2: case 5: case 11: case 13:
		return CODBOD_STANCE_WOODS;
	case 4: case 6: case 7: case 15:
		return CODBOD_STANCE_MASON;
	default:
		/* Mission 16, training, Trials, Hostiles and unassigned actors. */
		return CODBOD_STANCE_CIA;
	}
}

enum { CODBOD_FEEDBACK_DURATION_MS = 1000, CODBOD_FEEDBACK_FADE_MS = 160 };

static inline unsigned codbod_feedback_opacity(uint64_t now_ms, uint64_t until_ms) {
	if (now_ms >= until_ms) return 0;
	const uint64_t remaining = until_ms - now_ms;
	return remaining >= CODBOD_FEEDBACK_FADE_MS ? 255u :
	       (unsigned)((remaining * 255 + CODBOD_FEEDBACK_FADE_MS - 1) / CODBOD_FEEDBACK_FADE_MS);
}

static inline uint32_t codbod_stance_feedback(CodBodStanceFeedback *state, uint64_t now_ms,
                                               unsigned mission, unsigned pose, int playing) {
	enum { repeated_present_ms = 100, reset_ms = 250 };
	if (!playing) {
		const uint64_t gap = now_ms - state->last_play_ms;
		if (gap > reset_ms) {
			state->pose = 0;
			state->until_ms = 0;
		}
		/* A 30 FPS display can re-present the scene without new mission HUD draws.
		 * Retain only the running pulse while the same player is still sampled. */
		if (gap > repeated_present_ms || !pose || mission != state->mission) return 0;
	} else {
		state->last_play_ms = now_ms;
		if (state->mission != mission) {
			state->mission = mission;
			state->pose = 0;
			state->until_ms = 0;
		}
		/* Transition and settled samples share the destination pose. */
		if (pose > 0 && pose <= 3 && pose != state->pose) {
			state->until_ms = state->pose ? now_ms + CODBOD_FEEDBACK_DURATION_MS : 0;
			state->pose = pose;
		}
	}
	const uint32_t alpha = codbod_feedback_opacity(now_ms, state->until_ms);
	if (!alpha) return 0;
	const unsigned skin = codbod_stance_skin(state->mission);
	return CODQ_PLAYING | (state->pose << CODQ_POSTURE_SHIFT) |
	       (skin << CODQ_STANCE_CHARACTER_SHIFT) |
	       (alpha << CODQ_STANCE_ALPHA_SHIFT);
}

#endif
