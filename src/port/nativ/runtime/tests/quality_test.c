/*
 * quality_test.c - INSTR-31 phase 2 acceptance test for the RECOMP_AUTO_QUALITY controller
 * (runtime/platform/quality.c). Pure logic: synthetic frame series drive the state machine; every rule in
 * quality.h is pinned: EMA smoothing, hysteresis, cooldowns, the hard bounds (never below 1x render scale,
 * never above the tier base, texture-budget floor), determinism and the level-to-value mapping.
 * Exit 0 = PASS.
 *
 * Build: <llvm-mingw>/clang -O1 -g -Wall -I runtime/platform runtime/tests/quality_test.c
 *        runtime/platform/quality.c -o x/instr31/quality_test.exe
 */
#include <stdio.h>
#include <string.h>

#include "quality.h"

static int checks, fails;
#define CHECK(cond, name) do { checks++; if (!(cond)) { printf("FAIL: %s\n", name); fails++; } } while (0)

static const uint32_t BUDGET = 33333;   /* 30 fps */

/* feed frames until the controller reports a change (or n frames pass); returns the frame index (1-based) or 0 */
static int run_until_change(RecompQualityState *q, uint32_t us, int n, int *changes) {
	RecompQualityChange ch;
	for (int i = 0; i < n; i++) {
		memset(&ch, 0, sizeof ch);
		int c = recomp_quality_step(q, us, &ch);
		if (c) { (*changes)++; CHECK(ch.changed == 1 && ch.level == q->level, "change report matches state"); return i + 1; }
		if (ch.changed) { printf("FAIL: change flag without return value\n"); fails++; return 0; }
	}
	return 0;
}

static int run(RecompQualityState *q, uint32_t us, int n) { int c = 0; run_until_change(q, us, n, &c); return c; }

int main(void) {
	RecompQualityState q;
	int scale; uint32_t tex;
	int changes;

	/* 1. init: level 0, the tier's base values, safe minima, the EMA starts at the budget */
	recomp_quality_init(&q, 2, 1024, BUDGET);
	CHECK(q.level == 0 && q.base_scale == 2 && q.budget_us == BUDGET && q.ema_us == BUDGET, "init base");
	recomp_quality_current(&q, &scale, &tex);
	CHECK(scale == 2 && tex == 1024, "level 0 = tier base");
	recomp_quality_init(&q, 0, 0, 0);
	CHECK(q.base_scale == 1 && q.budget_us == 33333, "init clamps: scale >= 1, budget default");

	/* 2. a fast run never changes anything at level 0 */
	recomp_quality_init(&q, 2, 1024, BUDGET);
	CHECK(run(&q, 20000, 4000) == 0 && q.level == 0, "fast frames: no change at the base");
	/* the vsync-quantised cadence itself (33.3-34 ms at the 30 fps cap) is not a regression */
	recomp_quality_init(&q, 2, 1024, BUDGET);
	CHECK(run(&q, 33400, 4000) == 0 && q.level == 0, "33.4 ms cadence: no change");

	/* 3. a sustained regression steps down exactly once, after the EMA and the 60-frame run */
	recomp_quality_init(&q, 2, 1024, BUDGET);
	CHECK(run(&q, 60000, 40) == 0 && q.level == 0, "40 bad frames: EMA not bad long enough");
	changes = 0;
	{
		int at = run_until_change(&q, 60000, 200, &changes);
		CHECK(at >= 1 && at <= 120, "step down within the following 120 frames");
	}
	CHECK(q.level == 1 && changes == 1, "one step down to level 1");
	recomp_quality_current(&q, &scale, &tex);
	CHECK(scale == 1 && tex == 1024, "level 1: render scale 1, texture budget kept");
	CHECK(run(&q, 60000, RECOMP_QUALITY_COOLDOWN_DOWN - 1) == 0, "down cooldown blocks a second step");
	CHECK(q.level == 1, "still level 1 inside the cooldown");

	/* 4. saturation at level 3, with the bounds: never below 1x scale, budget reaches half the base */
	recomp_quality_init(&q, 1, 1024, BUDGET);
	changes = 0;
	for (int i = 0; i < 6000 && q.level < RECOMP_QUALITY_MAX_LEVEL; i++) { RecompQualityChange ch; memset(&ch, 0, sizeof ch); if (recomp_quality_step(&q, 60000, &ch)) changes++; }
	CHECK(q.level == RECOMP_QUALITY_MAX_LEVEL && changes == RECOMP_QUALITY_MAX_LEVEL, "bad run saturates at level 3");
	recomp_quality_current(&q, &scale, &tex);
	CHECK(scale == 1, "level 3: render scale never below 1");
	CHECK(tex == 512, "level 3: budget is half the tier base (1024 -> 512)");
	CHECK(run(&q, 60000, 2000) == 0 && q.level == RECOMP_QUALITY_MAX_LEVEL, "level 3 is final");
	/* a tiny tier's budget never falls below min_tex_mb */
	recomp_quality_init(&q, 1, 300, BUDGET);
	q.level = RECOMP_QUALITY_MAX_LEVEL;
	recomp_quality_current(&q, &scale, &tex);
	CHECK(tex == 256, "budget floor: a 300 MB tier clamps up to min_tex_mb 256");
	q.min_tex_mb = 400;   /* (only to prove the clamp direction: the caller never sets it above the base) */
	recomp_quality_current(&q, &scale, &tex);
	CHECK(tex == 400, "budget floor: never below min_tex_mb");

	/* 5. recovery: after the cooldown and 240 good frames the levels unwind back to the tier base */
	recomp_quality_init(&q, 2, 1024, BUDGET);
	q.level = 2; q.cooldown = 0; q.ema_us = 60000;   /* a degraded state that has just recovered */
	{
		int up = run_until_change(&q, 20000, 1000, &changes);
		CHECK(up > RECOMP_QUALITY_UP_FRAMES - 20 && up <= 1000, "step up after the good-frame run");
	}
	CHECK(q.level == 1, "one step up to level 1");
	CHECK(run(&q, 20000, RECOMP_QUALITY_COOLDOWN_UP - 1) == 0, "up cooldown blocks the next step");
	{
		int back = run_until_change(&q, 20000, 2000, &changes);
		CHECK(back > 0 && q.level == 0, "eventually back to the tier base");
	}
	recomp_quality_current(&q, &scale, &tex);
	CHECK(scale == 2 && tex == 1024, "level 0 restored exactly");

	/* 6. determinism: the same series gives the same state */
	{
		RecompQualityState a, b;
		recomp_quality_init(&a, 2, 1024, BUDGET);
		recomp_quality_init(&b, 2, 1024, BUDGET);
		int same = 1;
		for (int i = 0; i < 10000; i++) {
			const uint32_t us = (i % 7) ? 40000u : 20000u;   /* a mixed series */
			RecompQualityChange ca, cb;
			recomp_quality_step(&a, us, &ca); recomp_quality_step(&b, us, &cb);
			if (a.level != b.level || a.ema_us != b.ema_us || ca.level != cb.level) same = 0;
		}
		CHECK(same, "deterministic: identical state for identical input");
	}

	if (fails) { printf("quality_test: FAIL %d/%d checks\n", fails, checks); return 1; }
	printf("quality_test: PASS %d/%d checks\n", checks, checks);
	return 0;
}
