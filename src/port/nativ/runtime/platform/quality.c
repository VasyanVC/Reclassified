/*
 * quality.c - INSTR-31 phase 2: the RECOMP_AUTO_QUALITY controller (see quality.h for the contract).
 * Pure C, no OS dependency; compiled into the runtime and into runtime/tests/quality_test.c.
 *
 * The signal is an exponential moving average of the presented frame interval, not a single frame: at the
 * locked 30 fps cadence the interval is vsync-quantised (33.3 ms on the grid, 50 ms for a missed vblank), so
 * a per-frame comparison would either never fire or fire on every jittered frame. The EMA smooths the jitter
 * and still moves within ~10 frames of a real regression (1/8 weight).
 */
#include "quality.h"

#include <string.h>

static void quality_level_values(const RecompQualityState *q, int level, int *scale, uint32_t *tex) {
	uint32_t s = (uint32_t)(q->base_scale > 0 ? q->base_scale : 1);
	int sc = (int)s;
	uint32_t t = q->base_tex_mb;
	if (level >= 1 && sc > (int)q->min_scale) sc--;
	if (level >= 2) t = (t / 4) * 3;
	if (level >= 3) t = q->base_tex_mb / 2;   /* level 3 is half the tier base, not 3/8 of it */
	if (t && t < q->min_tex_mb) t = q->min_tex_mb;
	*scale = sc;
	*tex = t;
}

void recomp_quality_init(RecompQualityState *q, int base_scale, uint32_t base_tex_mb, uint32_t budget_us) {
	if (!q) return;
	memset(q, 0, sizeof *q);
	q->level = 0;
	q->base_scale = base_scale > 0 ? base_scale : 1;
	q->base_tex_mb = base_tex_mb;
	q->budget_us = budget_us ? budget_us : 33333u;
	q->min_scale = 1;
	q->min_tex_mb = 256;
	q->ema_us = q->budget_us;   /* (start at the budget: the first frames decide on their own) */
}

void recomp_quality_current(const RecompQualityState *q, int *render_scale, uint32_t *tex_budget_mb) {
	int sc = q ? q->base_scale : 1;
	uint32_t t = q ? q->base_tex_mb : 0;
	if (q) quality_level_values(q, q->level, &sc, &t);
	if (render_scale) *render_scale = sc;
	if (tex_budget_mb) *tex_budget_mb = t;
}

/* The watermarks are integer percentages of the budget: bad = 115 % (a missed vblank at 30 fps is 50 ms, so
 * only a sustained regression crosses it), good = 105 % (the vsync-quantised cadence itself sits at 100-104 %). */
static uint32_t watermark(uint32_t budget_us, int pct) {
	uint64_t v = (uint64_t)budget_us * (uint64_t)pct / 100u;
	return v > UINT32_MAX ? UINT32_MAX : (uint32_t)v;
}

int recomp_quality_step(RecompQualityState *q, uint32_t frame_us, RecompQualityChange *out) {
	if (!q) return 0;
	if (out) out->changed = 0;
	const uint32_t bad = watermark(q->budget_us, RECOMP_QUALITY_BAD_PCT);
	const uint32_t good = watermark(q->budget_us, RECOMP_QUALITY_GOOD_PCT);
	int changed = 0;
	/* EMA with a 1/8 weight; frame_us 0 (no interval yet) is ignored */
	if (frame_us) q->ema_us = (uint32_t)((int64_t)q->ema_us + ((int64_t)frame_us - (int64_t)q->ema_us) / RECOMP_QUALITY_EMA_DIV);
	if (q->cooldown > 0) q->cooldown--;
	if (q->ema_us > bad) {
		q->bad_run++;
		q->good_run = 0;
	} else if (q->ema_us < good) {
		q->good_run++;
		q->bad_run = 0;
	} else {   /* inside the hysteresis band: neither run advances */
		q->bad_run = 0;
		q->good_run = 0;
	}
	if (q->cooldown == 0 && q->bad_run >= RECOMP_QUALITY_DOWN_FRAMES && q->level < RECOMP_QUALITY_MAX_LEVEL) {
		q->level++;
		q->bad_run = 0;
		q->cooldown = RECOMP_QUALITY_COOLDOWN_DOWN;
		changed = 1;
	} else if (q->cooldown == 0 && q->good_run >= RECOMP_QUALITY_UP_FRAMES && q->level > 0) {
		q->level--;
		q->good_run = 0;
		q->cooldown = RECOMP_QUALITY_COOLDOWN_UP;
		changed = 1;
	}
	if (changed && out) {
		out->changed = 1;
		out->level = q->level;
		recomp_quality_current(q, &out->render_scale, &out->tex_budget_mb);
	}
	return changed;
}
