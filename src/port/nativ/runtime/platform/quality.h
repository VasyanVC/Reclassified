/*
 * quality.h - INSTR-31 phase 2: the RECOMP_AUTO_QUALITY controller.
 *
 * One job: given the presented frame interval, decide whether the *runtime-settable* quality levers should
 * move, with hysteresis and hard bounds. It is pure (no OS calls, no globals) so the policy is unit-testable
 * on a synthetic frame series; the caller (gfx_gpu.c's present) applies the result through the existing
 * render-scale request path and the texture-budget setter.
 *
 * Levers, in the order they are spent (each level keeps the previous level's settings):
 *   level 0: the tier's base values (render scale, GPU texture budget)
 *   level 1: render scale - 1 (never below RECOMP_AUTO_QUALITY_MIN_SCALE / min_scale, default 1)
 *   level 2: texture budget x 3/4 (never below min_tex_mb, default 256 MB)
 *   level 3: texture budget / 2
 * Nothing here can lose an asset: the texture budget only decides when the texture cache evicts (a miss
 * re-uploads from guest memory), so a budget too small costs uploads, never a wrong frame.
 *
 * Signal: an EMA of the frame interval (1/8 weight). Watermarks are percentages of the tier's frame budget:
 *   bad  = 115 %  (a missed vblank at 30 fps is 50 ms; only a sustained regression crosses this)
 *   good = 105 %  (the vsync-quantised 30 fps cadence itself sits at 100-104 %)
 * Hysteresis: N_DOWN (60) consecutive EMA-bad frames step down, then COOLDOWN_DOWN (180) frames of no further
 * step; N_UP (240) consecutive EMA-good frames step back up, then COOLDOWN_UP (300). Bounded: levels 0..3,
 * never above the tier base, never below 1x render scale. The defaults are PROVISIONAL until a clean-GPU
 * measurement calibrates them (report/instr31/phase1-2.md).
 */
#ifndef ATIV_QUALITY_H
#define ATIV_QUALITY_H

#include <stdint.h>

#define RECOMP_QUALITY_MAX_LEVEL 3
#define RECOMP_QUALITY_DOWN_FRAMES 60
#define RECOMP_QUALITY_UP_FRAMES 240
#define RECOMP_QUALITY_COOLDOWN_DOWN 180
#define RECOMP_QUALITY_COOLDOWN_UP 300
#define RECOMP_QUALITY_BAD_PCT 115    /* EMA over budget by 15 % */
#define RECOMP_QUALITY_GOOD_PCT 105   /* EMA under budget by <= 5 % over */
#define RECOMP_QUALITY_EMA_DIV 8      /* the EMA's weight: 1/8 per frame */

typedef struct RecompQualityState {
	int level;                 /* 0..RECOMP_QUALITY_MAX_LEVEL */
	int base_scale;            /* the tier's render scale */
	uint32_t base_tex_mb;      /* the tier's GPU texture budget */
	uint32_t budget_us;        /* the tier's frame budget (33333 at 30 fps) */
	uint32_t min_scale;        /* RECOMP_AUTO_QUALITY_MIN_SCALE, default 1 */
	uint32_t min_tex_mb;       /* RECOMP_AUTO_QUALITY_MIN_TEX_MB, default 256 */
	uint32_t ema_us;           /* the frame-interval EMA */
	int bad_run, good_run;     /* consecutive EMA-bad / EMA-good frames */
	int cooldown;              /* frames left before another step is allowed */
} RecompQualityState;

typedef struct RecompQualityChange {
	int changed;               /* 1 = level/render_scale/tex_budget_mb changed this frame */
	int level;
	int render_scale;
	uint32_t tex_budget_mb;
} RecompQualityChange;

/* Initialise for a tier. base_scale <= 0 falls back to 1; budget_us == 0 falls back to 33333. */
void recomp_quality_init(RecompQualityState *q, int base_scale, uint32_t base_tex_mb, uint32_t budget_us);
/* Feed one presented frame's interval in microseconds. Returns 1 when a change must be applied (out filled),
 * 0 otherwise (out->changed is cleared); `out` is optional. */
int recomp_quality_step(RecompQualityState *q, uint32_t frame_us, RecompQualityChange *out);
/* The values the current level asks for (reading them never changes state). */
void recomp_quality_current(const RecompQualityState *q, int *render_scale, uint32_t *tex_budget_mb);

#endif /* ATIV_QUALITY_H */
