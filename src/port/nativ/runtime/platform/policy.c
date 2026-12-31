/*
 * policy.c - INSTR-31 P0 draft: platform-neutral capability helpers and the resource-policy
 * resolver for caps.h. No OS headers: <stdlib.h>/<string.h> only (getenv parsing), so the same
 * file compiles for every planned target.
 *
 * Status: the tier/power call sites are converted (INSTR-31 phase 1/2), so `strict` checks a maintained
 * knob registry instead of a hard-wired 0. The legacy defaults reproduce today's values exactly
 * (contract C2, as amended for two levers by INSTR-30 Amendment A1.2):
 *
 *   render scale 1 (the real settings default), frame history 180, GPU texture budget 1024 MB,
 *   software cache 256 MB, no shader-cache cap, whole-4-GiB commit, HighQoS, 1 ms timer, 200 us
 *   vblank spin, legacy thread placement, no MMCSS, no startup timestamps.
 *
 * Values and thresholds are PROVISIONAL (INSTR-31 section 2.2 / research section 6.2); they are
 * calibrated by the P2/P3 measurement phases.
 *
 * Adoption candidate (INSTR-30 final pass): two defaults are deliberately NOT "today" any more, and
 * both are resolved here so every platform reads one snapshot:
 *   - sleep policy (RecompSleepPolicy): windowed/real-clock play -> timer (the INSTR-27 arm that cuts
 *     the legacy spin CPU ~93 %); a deterministic test/fixed-clock run (RECOMP_CLOCK=fixed) -> legacy,
 *     so the fixed-clock gate/ladder never depends on host wake latency. RECOMP_UNPACED is inert
 *     without the fixed clock (it only unpaces display.c together with it). RECOMP_SLEEP_POLICY always wins.
 *   - guest commit policy: reserve (the lazy 4 GiB arena; the D1 plat_commit_range fix keeps
 *     OS-mediated reads correct) by default, with RECOMP_COMMIT=whole as the explicit opt-out.
 * Everything else stays opt-in and legacy when unset.
 */
#include "caps.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* tier-table constants (PROVISIONAL). LEGACY_RENDER_SCALE is the real frozen default: settings_int
 * ("render_scale", 1) in gfx_gpu.c, and the gate reference is a 960x544 (1x) frame. INSTR-30 critic 4
 * P5: the earlier value 2 was wrong and made a forced-tier log call MID/HIGH "current-like". */
#define LEGACY_RENDER_SCALE 1
#define LEGACY_FRAME_HISTORY 180
#define LEGACY_GPU_TEX_MB 1024u
#define LEGACY_SOFT_TEX_MB 256u
#define LEGACY_VBLANK_SPIN_US 200u
#define LEGACY_TIMER_MS 1u

void recomp_caps_zero(RecompCaps *caps) {
	if (!caps) return;
	memset(caps, 0, sizeof *caps);
	caps->abi = RECOMP_CAPS_ABI;
	caps->size = (uint32_t)sizeof *caps;
	caps->battery_pct = -1;
	caps->tier = RECOMP_TIER_LEGACY;
}

const char *recomp_caps_tier_name(int tier) {
	switch (tier) {
	case RECOMP_TIER_LEGACY: return "legacy";
	case RECOMP_TIER_LOW: return "low";
	case RECOMP_TIER_MID: return "mid";
	case RECOMP_TIER_HIGH: return "high";
	case RECOMP_TIER_HANDHELD: return "handheld";
	case RECOMP_TIER_AUTO: return "auto";
	default: return "unknown";
	}
}

const char *recomp_caps_backend_name(int gpu_backend) {
	switch (gpu_backend) {
	case RECOMP_GPU_VULKAN: return "vulkan";
	case RECOMP_GPU_D3D12: return "direct3d12";
	case RECOMP_GPU_METAL: return "metal";
	case RECOMP_GPU_DEKO3D: return "deko3d";
	case RECOMP_GPU_SOFTWARE: return "software";
	default: return "unknown";
	}
}

const char *recomp_caps_power_name(int power_source) {
	switch (power_source) {
	case RECOMP_POWER_AC: return "ac";
	case RECOMP_POWER_BATTERY: return "battery";   /* RecompPowerSource value 2; RECOMP_POWERMODE_BATTERY (3) is a different enum (INSTR-30 critic 4 P7) */
	default: return "unknown";
	}
}

/* Adoption candidate: is this process a deterministic test/fixed-clock run? Only RECOMP_CLOCK=fixed is
 * a deterministic mode. RECOMP_UNPACED is NOT a trigger: display.c's unpaced() requires the fixed clock
 * (clock_fixed() && atol(RECOMP_UNPACED) != 0), so RECOMP_UNPACED alone - including the natural
 * "RECOMP_UNPACED=0" way to disable it - is real-clock windowed play and must keep the timer default.
 * The old code treated any non-empty RECOMP_UNPACED as deterministic, so RECOMP_UNPACED=0 silently
 * switched a windowed run to the legacy ~685 % CPU spin path (INSTR-30 critic 2 I-04). */
int recomp_policy_deterministic_mode(void) {
	const char *clock = getenv("RECOMP_CLOCK");
	return (clock && !strcmp(clock, "fixed")) ? 1 : 0;
}

const char *recomp_policy_sleep_name(int policy) {
	switch (policy) {
	case RECOMP_SLEEP_HYBRID: return "hybrid";
	case RECOMP_SLEEP_TIMER: return "timer";
	default: return "legacy";
	}
}

/* Heuristic from research 6.2: LOW if ram < 12 GB or vram < 4 GB or logical cores < 8 or the
 * device is hand-held; MID at 12 GB / 4 GB / 8 cores; HIGH at 24 GB / 8 GB / 12 cores; any missing
 * capability -> LOW (never MID on a guess). HANDHELD is never inferred on x86. */
int recomp_caps_tier_from(const RecompCaps *caps) {
	const uint64_t gb = 1024ull * 1024ull * 1024ull;
	if (!caps) return RECOMP_TIER_LOW;
	if (caps->handheld) return RECOMP_TIER_HANDHELD;
	if ((caps->unknown & (RECOMP_CAPS_UNKNOWN_CPU | RECOMP_CAPS_UNKNOWN_RAM)) != 0) return RECOMP_TIER_LOW;
	if (caps->cores_logical == 0 || caps->ram_total_bytes == 0) return RECOMP_TIER_LOW;
	if (caps->ram_total_bytes < 12 * gb || caps->vram_total_bytes < 4 * gb || caps->cores_logical < 8)
		return RECOMP_TIER_LOW;
	if (caps->ram_total_bytes >= 24 * gb && caps->vram_total_bytes >= 8 * gb && caps->cores_logical >= 12)
		return RECOMP_TIER_HIGH;
	return RECOMP_TIER_MID;
}

static uint32_t min_u32(uint32_t a, uint32_t b) { return a < b ? a : b; }
/* A worker count of 0 means "the code's own value (uncapped)" at the call sites, so a tier computation
 * must never produce 0 for a machine with too few cores (INSTR-30 critic 4 P17: a simulated 1-core CPU
 * yielded 0 decode workers and consumers read it as uncapped). */
static uint32_t at_least_one(uint32_t v) { return v ? v : 1u; }

/* The tier table's working set. LEGACY means "whatever the code does today" for the knobs the code
 * owns; numeric values are still filled so a log line can print them.
 * INSTR-30 reconciliation fixes: worker counts clamp to >= 1; HIGH's texture budget never resolves to 0
 * (unknown VRAM -> the conservative legacy 1024 MB instead of the old 0 -> caller fallback); the dead
 * power_high_qos column is removed (the platform reads allow_power_throttling/timer_scope/vblank_spin_us,
 * which are the power-policy arms' job - INSTR-30 critic 4 P4). */
static void apply_tier_knobs(const RecompCaps *caps, RecompPolicy *p) {
	const int ac = caps->power_source != RECOMP_POWER_BATTERY;
	const uint32_t cores = caps->cores_logical ? caps->cores_logical : 4;
	p->frame_budget_us = 33333;   /* the 30 fps target: the acceptance criterion's frame budget */
	switch (p->tier) {
	case RECOMP_TIER_HANDHELD:
		p->render_scale = 1;
		p->frame_history = 0;
		p->gpu_tex_budget_mb = 256;
		p->soft_texcache_mb = 0;
		p->shader_cache_cap_mb = 128;
		p->gpu_build_workers = 2;
		p->threads_cap = 3;
		p->post_aa = 0; p->post_sharpen_pct = 0;
		p->guest_commit_whole = 0;
		p->timer_ms = 1;
		p->vblank_spin_us = 0;
		break;
	case RECOMP_TIER_LOW:
		p->render_scale = 1;
		p->frame_history = 60;
		p->gpu_tex_budget_mb = 256;
		p->soft_texcache_mb = 128;
		p->shader_cache_cap_mb = 256;
		p->gpu_build_workers = 2;
		p->threads_cap = 4;
		p->decode_workers = at_least_one(min_u32(4, cores > 1 ? cores - 1 : 1));
		p->fetch_bbox_workers = 1;
		p->gxp_scan_threads = 2;
		p->post_aa = 0; p->post_sharpen_pct = 0;   /* (weak tier: no post overhead unless the user turned it on) */
		p->guest_commit_whole = 0;
		p->timer_ms = 1;
		p->vblank_spin_us = 0;
		break;
	case RECOMP_TIER_HIGH: {
		const uint32_t vram_mb = (uint32_t)(caps->vram_total_bytes / (1024ull * 1024ull));
		p->render_scale = 2;
		p->frame_history = 180;
		if (vram_mb) {
			p->gpu_tex_budget_mb = min_u32(1536u, (uint32_t)((uint64_t)vram_mb * 60u / 100u));
			if (p->gpu_tex_budget_mb == 0) p->gpu_tex_budget_mb = LEGACY_GPU_TEX_MB;   /* tiny/rounded VRAM: never fail open */
		} else {
			p->gpu_tex_budget_mb = LEGACY_GPU_TEX_MB;   /* VRAM unknown: conservative, never 0 -> caller fallback */
		}
		p->soft_texcache_mb = 256;
		p->shader_cache_cap_mb = 1024;
		p->gpu_build_workers = at_least_one(min_u32(8, (cores * 2) / 3));
		p->threads_cap = min_u32(12, cores > 2 ? cores - 2 : 2);
		p->decode_workers = at_least_one(min_u32(8, cores > 1 ? cores - 1 : 1));
		p->fetch_bbox_workers = 4;
		p->gxp_scan_threads = at_least_one(min_u32(4, cores / 3));
		p->guest_commit_whole = 1;
		p->timer_ms = 1;
		p->vblank_spin_us = LEGACY_VBLANK_SPIN_US;
		break;
	}
	case RECOMP_TIER_MID:
	default:
		p->render_scale = 2;
		p->frame_history = 120;
		p->gpu_tex_budget_mb = 768;
		p->soft_texcache_mb = 256;
		p->shader_cache_cap_mb = 512;
		p->gpu_build_workers = at_least_one(min_u32(4, (cores * 2 + 2) / 3));
		p->threads_cap = min_u32(8, cores > 2 ? cores - 2 : 2);
		p->decode_workers = at_least_one(min_u32(6, cores > 1 ? cores - 1 : 1));
		p->fetch_bbox_workers = at_least_one(min_u32(3, cores / 2));
		p->gxp_scan_threads = at_least_one(min_u32(4, cores / 3));
		p->guest_commit_whole = 1;
		p->timer_ms = 1;
		p->vblank_spin_us = ac ? LEGACY_VBLANK_SPIN_US : 0;
		break;
	}
	if (p->tier != RECOMP_TIER_LEGACY && !ac) {
		/* battery: no vblank spin (D5 target; PROVISIONAL) */
		p->vblank_spin_us = 0;
	}
}

static int env_int(const char *name, int fallback) {
	const char *v = getenv(name);
	if (!v || !*v) return fallback;
	if (!strcmp(v, "1") || !strcmp(v, "yes") || !strcmp(v, "on") || !strcmp(v, "games")) return 1;
	if (!strcmp(v, "0") || !strcmp(v, "no") || !strcmp(v, "off")) return 0;
	if (!strcmp(v, "legacy")) return 0;
	if (!strcmp(v, "adaptive")) return 1;
	if (!strcmp(v, "reserve")) return 1;
	if (!strcmp(v, "whole")) return 0;
	{
		char *end = 0;
		long n = strtol(v, &end, 10);
		if (end && end != v) return (int)n;
	}
	return fallback;
}

int recomp_policy_from_env(RecompPolicyInputs *in) {
	if (!in) return 0;
	memset(in, 0, sizeof *in);
	{
		const char *t = getenv("RECOMP_TIER");
		if (!t || !*t || !strcmp(t, "legacy")) in->tier = RECOMP_TIER_LEGACY;
		else if (!strcmp(t, "auto")) in->tier = RECOMP_TIER_AUTO;
		else if (!strcmp(t, "low")) in->tier = RECOMP_TIER_LOW;
		else if (!strcmp(t, "mid")) in->tier = RECOMP_TIER_MID;
		else if (!strcmp(t, "high")) in->tier = RECOMP_TIER_HIGH;
		else if (!strcmp(t, "handheld")) in->tier = RECOMP_TIER_HANDHELD;
		else in->tier = RECOMP_TIER_LEGACY;   /* invalid: legacy, never a guess */
	}
	in->strict = env_int("RECOMP_TIER_STRICT", 0);
	in->power_adaptive = env_int("RECOMP_POWER_POLICY", 0) == 1;
	{	/* Adoption candidate: reserve is the default; RECOMP_COMMIT=whole is the explicit opt-out. */
		const char *cm = getenv("RECOMP_COMMIT");
		in->commit_explicit = (cm && *cm) ? 1 : 0;
		in->commit_reserve = in->commit_explicit ? (env_int("RECOMP_COMMIT", 0) == 1) : 1;
	}
	{	/* Adoption candidate: the explicit sleep policy (legacy|spin|hybrid|timer). Unset is resolved
		 * by mode in recomp_policy_resolve(): timer in play, legacy in a deterministic test/fixed-clock run. */
		const char *sp = getenv("RECOMP_SLEEP_POLICY");
		in->sleep_explicit = (sp && *sp) ? 1 : 0;
		in->sleep_policy = RECOMP_SLEEP_LEGACY;
		if (in->sleep_explicit) {
			if (!strcmp(sp, "legacy") || !strcmp(sp, "spin")) in->sleep_policy = RECOMP_SLEEP_LEGACY;
			else if (!strcmp(sp, "hybrid")) in->sleep_policy = RECOMP_SLEEP_HYBRID;
			else if (!strcmp(sp, "timer")) in->sleep_policy = RECOMP_SLEEP_TIMER;
			else fprintf(stderr, "    policy: RECOMP_SLEEP_POLICY='%s' is not legacy|hybrid|timer|spin: legacy (explicit)\n", sp);
		}
	}
	in->timer_ms = env_int("RECOMP_TIMER_MS", 0);
	{	/* RECOMP_POWER_POLICY=legacy|performance|balanced|battery|adaptive (INSTR-31 phase 2 skeleton).
		 * adaptive: performance on AC, battery on DC -- resolved from the capability snapshot, never guessed. */
		const char *pm = getenv("RECOMP_POWER_POLICY");
		if (!pm || !*pm || !strcmp(pm, "legacy")) in->power_mode = RECOMP_POWERMODE_LEGACY;
		else if (!strcmp(pm, "performance")) in->power_mode = RECOMP_POWERMODE_PERFORMANCE;
		else if (!strcmp(pm, "balanced")) in->power_mode = RECOMP_POWERMODE_BALANCED;
		else if (!strcmp(pm, "battery")) in->power_mode = RECOMP_POWERMODE_BATTERY;
		else if (!strcmp(pm, "adaptive")) in->power_mode = 100;   /* resolved in recomp_policy_resolve */
		else in->power_mode = RECOMP_POWERMODE_LEGACY;
	}
	{	/* RECOMP_THREADS=<n>: a process-wide cap on the worker threads the tier knobs size (0/unset = uncapped) */
		const char *th = getenv("RECOMP_THREADS");
		long n = th && *th ? strtol(th, 0, 10) : 0;
		if (n < 0) n = 0; if (n > 64) n = 64;
		in->threads = (int)n;
	}
	in->auto_quality = env_int("RECOMP_AUTO_QUALITY", 0);
	{
		const char *tp = getenv("RECOMP_THREAD_POLICY");
		if (tp && !strcmp(tp, "ideal")) in->thread_policy = RECOMP_THREAD_IDEAL;
		else if (tp && !strcmp(tp, "mmcss")) in->thread_policy = RECOMP_THREAD_MMCSS;
		else in->thread_policy = RECOMP_THREAD_LEGACY;
	}
	in->mmcss_games = env_int("RECOMP_MMCSS", 0);
	in->startup_ts = env_int("RECOMP_STARTUP_TS", 0);
	in->caps_log = env_int("RECOMP_CAPS_LOG", 0);
	return 0;
}

/* ---------------------------------------------------------------- strict diagnostic (V9/T8)
 * INSTR-30 critic 4 P3: `hard_coded_knobs` was hard-wired to 0, so RECOMP_TIER_STRICT could never fire -
 * a self-fulfilling test. It is now computed from a maintained registry: every tier-table knob that the
 * resolver fills is listed with the call site that consumes it. A new knob added to RecompPolicy without a
 * consumer must be added here with wired = 0, which makes strict mode fail with exit 3.
 * This is a maintained table, not an automatic proof; caps_test asserts the expected entry count so an
 * accidental removal is caught. */
typedef struct { const char *knob; const char *consumer; int wired; } TierKnobEntry;
static const TierKnobEntry tier_knob_registry[] = {
	{ "render_scale", "gfx/gfx_gpu.c render_scale_init (tier != LEGACY)", 1 },
	{ "frame_history", "gfx/gfx_gpu.c hist_len (tier != LEGACY)", 1 },
	{ "gpu_tex_budget_mb", "gfx/gfx_gpu.c tex budget (tier != LEGACY)", 1 },
	{ "soft_texcache_mb", "gfx/gfx_soft.c soft cache (tier != LEGACY)", 1 },
	{ "shader_cache_cap_mb", "gfx/gfx_gpu.c shader cache cap (tier != LEGACY)", 1 },
	{ "gpu_build_workers", "gfx/gfx_gpu.c decode/build workers (tier != LEGACY)", 1 },
	{ "decode_workers", "gfx/gfx_soft.c decode threads (tier != LEGACY)", 1 },
	{ "fetch_bbox_workers", "gfx/gfx_gpu.c fetch bbox threads (tier != LEGACY)", 1 },
	{ "gxp_scan_threads", "gfx/gxp_index.c scan threads (tier != LEGACY)", 1 },
	{ "threads_cap", "recomp_policy_thread_count (RECOMP_THREADS/tier)", 1 },
	{ "vblank_spin_us", "gfx/display.c vb_spin_us (tier != LEGACY)", 1 },
	{ "guest_commit_whole", "platform/platform_win32.c commit_reserve_only", 1 },
	{ "timer_ms", "platform/platform_win32.c plat_power_policy_begin", 1 },
	{ "post_aa", "gfx/post.c tier post AA (tier != LEGACY)", 1 },
	{ "post_sharpen_pct", "gfx/post.c tier sharpen (tier != LEGACY)", 1 }
};
uint32_t recomp_policy_tier_registry_size(void) {
	return (uint32_t)(sizeof tier_knob_registry / sizeof tier_knob_registry[0]);
}
uint32_t recomp_policy_tier_unwired_knobs(void) {
	uint32_t n = 0;
	for (size_t i = 0; i < sizeof tier_knob_registry / sizeof tier_knob_registry[0]; i++)
		if (!tier_knob_registry[i].wired) n++;
	return n;
}

int recomp_policy_resolve(const RecompCaps *caps, const RecompPolicyInputs *in, RecompPolicy *out) {
	if (!out) return 0;
	memset(out, 0, sizeof *out);
	out->tier = RECOMP_TIER_LEGACY;
	out->render_scale = LEGACY_RENDER_SCALE;
	out->frame_history = LEGACY_FRAME_HISTORY;
	out->gpu_tex_budget_mb = LEGACY_GPU_TEX_MB;
	out->soft_texcache_mb = LEGACY_SOFT_TEX_MB;
	out->shader_cache_cap_mb = 0;
	out->guest_commit_whole = 1;
	out->timer_ms = LEGACY_TIMER_MS;
	out->vblank_spin_us = LEGACY_VBLANK_SPIN_US;
	out->present_mode = RECOMP_PRESENT_VSYNC;
	out->thread_policy = RECOMP_THREAD_LEGACY;
	out->mmcss_games = 0;
	out->startup_ts = 0;
	out->caps_log = 0;
	out->legacy = 1;
	/* INSTR-31 phase 2 skeleton: today's power behaviour is legacy (throttling denied, 1 ms timer held for the
	 * process lifetime, no MMCSS, no affinity hook) and today's thread counts are the code's own. */
	out->power_mode = RECOMP_POWERMODE_LEGACY;
	out->allow_power_throttling = 0;
	out->timer_scope = 0;
	out->present_mmcss = 0;
	out->present_priority = 0;
	out->guest_affinity = 0;
	out->threads_cap = 0;
	out->auto_quality = 0;
	out->frame_budget_us = 33333;
	out->post_aa = 1;            /* today: FXAA on by default (settings "post_aa") */
	out->post_sharpen_pct = 35;  /* today: CAS sharpening 0.35 (settings "sharpen") */
	/* The five tier-owned knobs the P0 contract counted as hard-coded (render scale, history, texture budget,
	 * software cache, worker count/power) are converted by INSTR-31 phase 1/2 call sites; strict mode now
	 * checks the maintained registry above instead of asserting 0 (INSTR-30 critic 4 P3). */
	out->hard_coded_knobs = recomp_policy_tier_unwired_knobs();
	if (!in) return 0;
	if (in->startup_ts || in->caps_log) {
		out->startup_ts = in->startup_ts;
		out->caps_log = in->caps_log;
	}
	if (in->tier == RECOMP_TIER_LEGACY || in->tier == RECOMP_TIER_AUTO) {
		/* AUTO still asks the heuristic, but the runtime stays legacy until the call sites land */
		out->tier = in->tier == RECOMP_TIER_AUTO ? recomp_caps_tier_from(caps) : RECOMP_TIER_LEGACY;
		if (in->tier == RECOMP_TIER_AUTO) {
			out->legacy = 0;
			apply_tier_knobs(caps, out);
		}
	} else {
		out->tier = in->tier;
		out->legacy = 0;
		apply_tier_knobs(caps, out);
	}
	/* Adoption candidate: mode-aware defaults for the two adopted levers, resolved after the tier table so
	 * an unset RECOMP_COMMIT means reserve for every tier (LOW/HANDHELD already choose reserve). */
	out->sleep_policy = in->sleep_explicit ? in->sleep_policy
	                   : (recomp_policy_deterministic_mode() ? RECOMP_SLEEP_LEGACY : RECOMP_SLEEP_TIMER);
	out->sleep_defaulted = in->sleep_explicit ? 0 : 1;
	/* reserve unless the user explicitly asked for whole: this also covers direct callers that did not go
	 * through recomp_policy_from_env() (unit tests), where commit_reserve is 0 and commit_explicit is 0. */
	out->guest_commit_whole = (in->commit_explicit && !in->commit_reserve) ? 1 : 0;
	out->commit_defaulted = in->commit_explicit ? 0 : 1;
	if (in->power_adaptive) {
		out->legacy = 0;
		if (caps && caps->power_source == RECOMP_POWER_BATTERY) {
			out->vblank_spin_us = 0;
			out->timer_ms = 1;   /* only while guest timeouts are live: caller scopes it */
		}
	}
	if (in->commit_reserve) {
		/* reserve: explicit RECOMP_COMMIT=reserve keeps the old "a knob is set, not pure legacy" meaning;
		 * the adoption default (unset) resolves to reserve without flipping `legacy`, because every other
		 * call site must still see today's tier/power values. */
		if (in->commit_explicit) out->legacy = 0;
		out->guest_commit_whole = 0;
	}
	if (in->timer_ms) {
		out->legacy = 0;
		out->timer_ms = (uint32_t)in->timer_ms;
	}
	if (in->thread_policy != RECOMP_THREAD_LEGACY) {
		out->legacy = 0;
		out->thread_policy = in->thread_policy;
	}
	if (in->mmcss_games) {
		out->legacy = 0;
		out->mmcss_games = 1;
	}
	/* INSTR-31 phase 2: the energy/thread skeleton. The four arms differ only in what they allow Windows to do with
	 * this process; nothing here changes rendering or guest-visible synchronisation. */
	if (in->power_mode != 100 /* adaptive */) {
		out->power_mode = in->power_mode;
	} else {
		const int dc = caps && caps->power_source == RECOMP_POWER_BATTERY;
		out->power_mode = dc ? RECOMP_POWERMODE_BATTERY : RECOMP_POWERMODE_PERFORMANCE;
	}
	if (out->power_mode != RECOMP_POWERMODE_LEGACY) {
		out->legacy = 0;
		switch (out->power_mode) {
		case RECOMP_POWERMODE_PERFORMANCE:   /* legacy's grants, made explicit: no throttling, 1 ms timer held, MMCSS on request */
			out->allow_power_throttling = 0; out->timer_scope = 0; out->timer_ms = 1;
			out->present_priority = 1;
			break;
		case RECOMP_POWERMODE_BALANCED:      /* fast while running, hands the machine back when paused or finished */
			out->allow_power_throttling = 0; out->timer_scope = 1; out->timer_ms = 1;
			out->vblank_spin_us = 0;
			break;
		case RECOMP_POWERMODE_BATTERY:       /* let Windows throttle (EcoQoS), scoped timer, no spin */
		default:
			out->allow_power_throttling = 1; out->timer_scope = 1; out->timer_ms = 1;
			out->vblank_spin_us = 0;
			break;
		}
		if (in->mmcss_games || out->power_mode == RECOMP_POWERMODE_PERFORMANCE) out->present_mmcss = in->mmcss_games;
	}
	if (in->mmcss_games) out->present_mmcss = 1;
	if (in->thread_policy == RECOMP_THREAD_MMCSS) out->present_mmcss = 1;   /* INSTR-30 critic 4 P16: thread_policy=mmcss now reaches the platform hook */
	if (in->thread_policy == RECOMP_THREAD_IDEAL) out->guest_affinity = 1;
	if (in->threads) {
		out->legacy = 0;
		out->threads_cap = (uint32_t)in->threads;
	}
	if (in->auto_quality) {
		out->legacy = 0;
		out->auto_quality = 1;
	}
	return 0;
}

int policy_apply(const RecompCaps *caps, const RecompPolicyInputs *in, RecompPolicy *out) {
	int rc = recomp_policy_resolve(caps, in, out);
	if (in && in->strict && out && out->hard_coded_knobs != 0) return 3;   /* V9/T8 diagnostic */
	return rc;
}

/* RECOMP_SIM_* forced overrides (research 6.3): policy-path tests on one machine. Every applied
 * key is recorded in caps->simulated, so a run is self-describing; values are clamped to sane
 * ranges and an unparsable value is ignored (never guessed). */
uint32_t recomp_caps_apply_sim(RecompCaps *caps) {
	uint32_t applied = 0;
	const uint64_t mb = 1024ull * 1024ull;
	const char *v;
	if (!caps) return 0;
	if ((v = getenv("RECOMP_SIM_CORES")) != 0 && *v) {
		char *end = 0;
		long n = strtol(v, &end, 10);
		if (end && end != v && n >= 1 && n <= 256) {
			caps->cores_logical = (uint32_t)n;
			caps->cores_physical = caps->smt ? (uint32_t)(n / 2 ? n / 2 : 1) : (uint32_t)n;
			caps->unknown &= ~RECOMP_CAPS_UNKNOWN_CPU;
			applied |= RECOMP_SIM_CORES;
		}
	}
	if ((v = getenv("RECOMP_SIM_HYBRID")) != 0 && *v) {
		caps->hybrid = !strcmp(v, "1") || !strcmp(v, "yes");
		applied |= RECOMP_SIM_HYBRID;
	}
	if ((v = getenv("RECOMP_SIM_RAM_MB")) != 0 && *v) {
		char *end = 0;
		long n = strtol(v, &end, 10);
		if (end && end != v && n > 0) {
			caps->ram_total_bytes = (uint64_t)n * mb;
			caps->unknown &= ~RECOMP_CAPS_UNKNOWN_RAM;
			applied |= RECOMP_SIM_RAM;
		}
	}
	if ((v = getenv("RECOMP_SIM_VRAM_MB")) != 0 && *v) {
		char *end = 0;
		long n = strtol(v, &end, 10);
		if (end && end != v && n >= 0) {
			caps->vram_total_bytes = (uint64_t)n * mb;
			caps->unknown &= ~RECOMP_CAPS_UNKNOWN_GPU;
			applied |= RECOMP_SIM_VRAM;
		}
	}
	if ((v = getenv("RECOMP_SIM_VENDOR")) != 0 && *v) {
		snprintf(caps->gpu_vendor, sizeof caps->gpu_vendor, "%s", v);
		applied |= RECOMP_SIM_VENDOR;
	}
	if ((v = getenv("RECOMP_SIM_GPU_BACKEND")) != 0 && *v) {
		int b = RECOMP_GPU_UNKNOWN;
		if (!strcmp(v, "vulkan")) b = RECOMP_GPU_VULKAN;
		else if (!strcmp(v, "direct3d12") || !strcmp(v, "d3d12")) b = RECOMP_GPU_D3D12;
		else if (!strcmp(v, "metal")) b = RECOMP_GPU_METAL;
		else if (!strcmp(v, "deko3d")) b = RECOMP_GPU_DEKO3D;
		else if (!strcmp(v, "software")) b = RECOMP_GPU_SOFTWARE;
		if (b != RECOMP_GPU_UNKNOWN) {
			caps->gpu_backend = b;
			applied |= RECOMP_SIM_BACKEND;
		}
	}
	if ((v = getenv("RECOMP_SIM_ON_BATTERY")) != 0 && *v) {
		if (!strcmp(v, "1") || !strcmp(v, "yes")) {
			caps->power_source = RECOMP_POWER_BATTERY;
			applied |= RECOMP_SIM_BATTERY;
		} else if (!strcmp(v, "0") || !strcmp(v, "no")) {
			caps->power_source = RECOMP_POWER_AC;
			applied |= RECOMP_SIM_BATTERY;
		}
	}
	caps->simulated = applied;
	return applied;
}

/* ---------------------------------------------------------------- INSTR-31 phase 1/2: the process policy snapshot
 * One resolve per process, after the environment is final and before any worker thread exists (main.c calls
 * recomp_runtime_policy_init() there; a late first caller still gets the same values because the environment
 * does not change after start). Every call site reads the snapshot and keeps today's behaviour when
 * `legacy` is 1 -- i.e. when RECOMP_TIER, RECOMP_POWER_POLICY, RECOMP_AUTO_QUALITY, RECOMP_COMMIT,
 * RECOMP_THREADS or RECOMP_THREAD_POLICY=ideal is not set. The two adoption-candidate defaults (sleep
 * policy, guest commit) are separate fields and print one line every run so the effective mode is
 * always in session.log. */
static RecompCaps rt_caps;
static RecompPolicy rt_policy;
static volatile int rt_policy_ready;
static RecompPolicyInputs rt_inputs;

static void runtime_policy_resolve(void) {
	recomp_caps_zero(&rt_caps);
	recomp_caps_probe(&rt_caps);       /* platform snapshot: undefined fields stay 0 + UNKNOWN bits */
	recomp_caps_apply_sim(&rt_caps);   /* RECOMP_SIM_*: forced-tier tests on one machine */
	recomp_policy_from_env(&rt_inputs);
	/* Interactive Reclassified runs only. Read the actual power source once per
	 * launch, including Play after unplugging an already open launcher. Keep
	 * the running timer precise, but sleep through the vblank tail on DC. */
	if (rt_caps.power_source == RECOMP_POWER_BATTERY && !rt_caps.simulated &&
	    env_int("RECOMP_CODBOD_PRESENT_ECONOMY", 0) && !env_int("RECOMP_HEADLESS", 0) &&
	    !recomp_policy_deterministic_mode() && !getenv("RECOMP_POWER_POLICY")) {
		rt_inputs.power_mode = env_int("RECOMP_CODBOD_SOFTWARE", 0)
		    ? RECOMP_POWERMODE_BATTERY : RECOMP_POWERMODE_BALANCED;
	}
	policy_apply(&rt_caps, &rt_inputs, &rt_policy);
	if (rt_policy.tier != RECOMP_TIER_LEGACY) rt_caps.tier = rt_policy.tier;
	rt_policy_ready = 1;
	/* Adoption candidate: one line every run, so a capture/log proves which sleep and commit policy the
	 * process actually resolved (D2's "the default is proven by a log line" rule). */
	if (rt_inputs.sleep_explicit == 0 || rt_inputs.commit_explicit == 0) {
		char sleep_why[128];
		if (rt_inputs.sleep_explicit) snprintf(sleep_why, sizeof sleep_why, "explicit");
		else snprintf(sleep_why, sizeof sleep_why, "%s", recomp_policy_deterministic_mode()
			? "default: deterministic test/fixed-clock run keeps legacy sleeps"
			: "default: windowed play uses timer sleeps");
		fprintf(stderr, "    policy: adoption defaults: sleep %s (%s), guest commit %s (%s)\n",
		        recomp_policy_sleep_name(rt_policy.sleep_policy), sleep_why,
		        rt_policy.guest_commit_whole ? "whole" : "reserve",
		        rt_inputs.commit_explicit ? "explicit" : "default: reserve lazy arena");
	}
	if (rt_policy.caps_log || !rt_policy.legacy) {
		const uint64_t mb = 1024ull * 1024ull;
		fprintf(stderr, "    cap: %s %s, %u physical / %u logical cores, %llu MB RAM, %llu MB VRAM, backend %s, power %s%s, tier %s\n",
		        rt_caps.platform[0] ? rt_caps.platform : "unknown", rt_caps.cpu_name[0] ? rt_caps.cpu_name : "unknown",
		        rt_caps.cores_physical, rt_caps.cores_logical,
		        (unsigned long long)(rt_caps.ram_total_bytes / mb), (unsigned long long)(rt_caps.vram_total_bytes / mb),
		        recomp_caps_backend_name(rt_caps.gpu_backend), recomp_caps_power_name(rt_caps.power_source),
		        rt_caps.simulated ? " (simulated)" : "", recomp_caps_tier_name(rt_policy.tier));
		fprintf(stderr, "    tier: %s%s, render scale %d, history %d, tex %u MB, soft %u MB, shader cache %u MB, workers %u, threads cap %u, commit %s, sleep %s, power %s, auto quality %d\n",
		        recomp_caps_tier_name(rt_policy.tier), rt_policy.legacy ? " (legacy: no knob changes behaviour)" : "",
		        rt_policy.render_scale, rt_policy.frame_history, rt_policy.gpu_tex_budget_mb, rt_policy.soft_texcache_mb,
		        rt_policy.shader_cache_cap_mb, rt_policy.gpu_build_workers, rt_policy.threads_cap,
		        rt_policy.guest_commit_whole ? "whole" : "reserve", recomp_policy_sleep_name(rt_policy.sleep_policy),
		        recomp_policy_power_name(rt_policy.power_mode), rt_policy.auto_quality);
	}
}

const RecompPolicy *recomp_runtime_policy(void) {
	if (__atomic_load_n(&rt_policy_ready, __ATOMIC_ACQUIRE)) return &rt_policy;
	runtime_policy_resolve();
	return &rt_policy;
}
const RecompCaps *recomp_runtime_caps(void) { recomp_runtime_policy(); return &rt_caps; }
void recomp_runtime_policy_init(void) { (void)recomp_runtime_policy(); }
void recomp_runtime_policy_reset(void) { __atomic_store_n(&rt_policy_ready, 0, __ATOMIC_RELEASE); }
const char *recomp_policy_power_name(int mode) {
	switch (mode) {
	case RECOMP_POWERMODE_PERFORMANCE: return "performance";
	case RECOMP_POWERMODE_BALANCED: return "balanced";
	case RECOMP_POWERMODE_BATTERY: return "battery";
	default: return "legacy";
	}
}
/* This platform hook only reads process limits when a pool is started.
 * Keep the resolved quality, tier and explicit upper bounds independent. */
#ifdef _WIN32
uint32_t recomp_win32_worker_count(uint32_t want);
#endif
uint32_t recomp_policy_thread_count(uint32_t want) {
	const RecompPolicy *p = recomp_runtime_policy();
	if (p->threads_cap && want > p->threads_cap) want = p->threads_cap;
#ifdef _WIN32
	return recomp_win32_worker_count(want);
#else
	return want;
#endif
}
