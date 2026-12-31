/*
 * caps_test.c - INSTR-31 P0 acceptance test for the portable capability/policy skeleton.
 * Links policy.c (platform-neutral) + caps_win32.c (probe). Covers V9's static requirements:
 * unknown -> LOW, the MID/HIGH/LOW heuristic boundaries, handheld never inferred, forced tiers,
 * legacy defaults reproducing today's code, strict mode failing while a hard-coded knob exists
 * (T8), battery/adaptive behaviour, and simulation invariance (a simulated vendor/backend changes
 * no render knob at a fixed tier). Exit 0 = PASS.
 *
 * Build: <llvm-mingw>/clang -O1 -g -Wall -I runtime/platform runtime/tests/caps_test.c
 *        runtime/platform/policy.c runtime/platform/caps_win32.c -o x/instr31/caps_test.exe
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "caps.h"

static int checks, fails;
#define CHECK(cond, name) do { checks++; if (!(cond)) { printf("FAIL: %s\n", name); fails++; } } while (0)

static void fixture(RecompCaps *c, unsigned ram_gb, unsigned vram_gb, unsigned cores) {
	recomp_caps_zero(c);
	c->cores_physical = cores / 2 ? cores / 2 : 1;
	c->cores_logical = cores;
	c->smt = cores % 2 == 0;
	c->ram_total_bytes = (uint64_t)ram_gb * 1024ull * 1024ull * 1024ull;
	c->vram_total_bytes = (uint64_t)vram_gb * 1024ull * 1024ull * 1024ull;
	c->unknown = 0;
	c->gpu_backend = RECOMP_GPU_VULKAN;
	c->power_source = RECOMP_POWER_AC;
	c->present_modes = 1;
}

static void inputs(RecompPolicyInputs *in, int tier) {
	memset(in, 0, sizeof *in);
	in->tier = tier;
}

int main(void) {
	RecompCaps caps;
	RecompPolicyInputs in;
	RecompPolicy pol;
	RecompCaps sim;
	int rc;

	/* the adoption-candidate defaults read these; a caller's shell must not steer the test */
	_putenv("RECOMP_CLOCK=");
	_putenv("RECOMP_UNPACED=");
	_putenv("RECOMP_SLEEP_POLICY=");
	_putenv("RECOMP_COMMIT=");

	/* 1. unknown capability -> LOW, never a guess */
	recomp_caps_zero(&caps);
	CHECK(recomp_caps_tier_from(&caps) == RECOMP_TIER_LOW, "zero caps -> LOW");
	caps.unknown = RECOMP_CAPS_UNKNOWN_CPU | RECOMP_CAPS_UNKNOWN_RAM;
	caps.ram_total_bytes = 32ull * 1024 * 1024 * 1024;
	caps.cores_logical = 16;
	CHECK(recomp_caps_tier_from(&caps) == RECOMP_TIER_LOW, "unknown CPU/RAM flags -> LOW");

	/* 2. heuristic boundaries (research 6.2) */
	fixture(&caps, 8, 2, 4);
	CHECK(recomp_caps_tier_from(&caps) == RECOMP_TIER_LOW, "8 GB / 2 GB / 4 cores -> LOW");
	fixture(&caps, 16, 4, 8);
	CHECK(recomp_caps_tier_from(&caps) == RECOMP_TIER_MID, "16 GB / 4 GB / 8 cores -> MID");
	fixture(&caps, 32, 8, 12);
	CHECK(recomp_caps_tier_from(&caps) == RECOMP_TIER_HIGH, "32 GB / 8 GB / 12 cores -> HIGH");
	fixture(&caps, 16, 8, 12);   // this machine's shape: RAM < 24 GB keeps it MID
	CHECK(recomp_caps_tier_from(&caps) == RECOMP_TIER_MID, "16 GB / 8 GB / 12 cores -> MID (not HIGH)");
	fixture(&caps, 16, 2, 12);
	CHECK(recomp_caps_tier_from(&caps) == RECOMP_TIER_LOW, "2 GB VRAM -> LOW (VRAM pressure path)");
	fixture(&caps, 8, 8, 16);
	caps.handheld = 1;
	CHECK(recomp_caps_tier_from(&caps) == RECOMP_TIER_HANDHELD, "handheld flag -> HANDHELD");

	/* 3. legacy tier/power defaults reproduce today's code exactly (contract C2), except the two
	 * adoption-candidate levers: reserve commit and timer sleep outside a deterministic run. */
	inputs(&in, RECOMP_TIER_LEGACY);
	rc = policy_apply(&caps, &in, &pol);
	CHECK(rc == 0, "legacy resolve returns 0");
	CHECK(pol.legacy == 1, "legacy flag set");
	CHECK(pol.render_scale == 1 && pol.frame_history == 180 && pol.gpu_tex_budget_mb == 1024 &&
	      pol.soft_texcache_mb == 256 && pol.shader_cache_cap_mb == 0, "legacy cache/scale values (real default scale 1)");
	CHECK(pol.guest_commit_whole == 0 && pol.commit_defaulted == 1, "adoption default: reserve commit (lazy arena)");
	CHECK(pol.sleep_policy == RECOMP_SLEEP_TIMER && pol.sleep_defaulted == 1,
	      "adoption default: timer sleeps outside a deterministic test/fixed-clock run");
	CHECK(pol.timer_ms == 1 && pol.vblank_spin_us == 200, "legacy timer/spin values");
	CHECK(pol.post_aa == 1 && pol.post_sharpen_pct == 35, "legacy post-processing defaults (FXAA 1, sharpen 35)");
	CHECK(pol.present_mode == RECOMP_PRESENT_VSYNC && pol.thread_policy == RECOMP_THREAD_LEGACY,
	      "legacy present/thread policy");
	inputs(&in, RECOMP_TIER_LEGACY);
	in.startup_ts = 1;
	in.caps_log = 1;
	CHECK(policy_apply(&caps, &in, &pol) == 0 && pol.legacy == 1 && pol.startup_ts == 1 && pol.caps_log == 1,
	      "instrumentation flags do not change behaviour, only logging");

	/* 4. forced LOW/HANDHELD bundles */
	inputs(&in, RECOMP_TIER_LOW);
	CHECK(policy_apply(&caps, &in, &pol) == 0, "forced LOW resolves");
	CHECK(pol.render_scale == 1 && pol.frame_history == 60 && pol.gpu_tex_budget_mb == 256 &&
	      pol.soft_texcache_mb == 128 && pol.shader_cache_cap_mb == 256, "LOW knobs");
	CHECK(pol.guest_commit_whole == 0 && pol.vblank_spin_us == 0, "LOW commit/energy");
	CHECK(pol.post_aa == 0 && pol.post_sharpen_pct == 0, "LOW post-processing off by default");
	inputs(&in, RECOMP_TIER_HANDHELD);
	policy_apply(&caps, &in, &pol);
	CHECK(pol.render_scale == 1 && pol.frame_history == 0 && pol.soft_texcache_mb == 0 &&
	      pol.gpu_build_workers == 2 && pol.vblank_spin_us == 0, "HANDHELD knobs");
	inputs(&in, RECOMP_TIER_HIGH);
	policy_apply(&caps, &in, &pol);
	CHECK(pol.render_scale == 2 && pol.frame_history == 180 && pol.gpu_tex_budget_mb == 1536,
	      "HIGH texture budget = min(1536, 60 % of VRAM) = 1536 at 8 GB");
	/* INSTR-30 critic 4 P5: unknown VRAM must fail closed to the legacy 1024 MB, never 0 (0 used to make the
	 * consumer fall back silently). */
	{	RecompCaps novram = caps; novram.vram_total_bytes = 0; RecompPolicy pol3;
		inputs(&in, RECOMP_TIER_HIGH); policy_apply(&novram, &in, &pol3);
		CHECK(pol3.gpu_tex_budget_mb == 1024, "HIGH with unknown VRAM: 1024 MB fail-closed, not 0");
	}
	inputs(&in, RECOMP_TIER_MID);
	policy_apply(&caps, &in, &pol);
	CHECK(pol.render_scale == 2 && pol.frame_history == 120 && pol.gpu_tex_budget_mb == 768, "MID knobs");
	/* INSTR-30 critic 4 P17: a 1-core machine must not compute 0 workers (0 means "uncapped" at the call sites). */
	{	RecompCaps one = caps; one.cores_logical = 1; one.cores_physical = 1; RecompPolicy pol4; int t;
		int tiers[3] = { RECOMP_TIER_LOW, RECOMP_TIER_MID, RECOMP_TIER_HIGH };
		for (t = 0; t < 3; t++) {
			inputs(&in, tiers[t]); policy_apply(&one, &in, &pol4);
			CHECK(pol4.decode_workers >= 1 && pol4.gpu_build_workers >= 1 &&
			      pol4.gxp_scan_threads >= 1 && pol4.fetch_bbox_workers >= 1,
			      "1 simulated core: every worker count >= 1");
		}
	}

	/* 5. AUTO resolves the heuristic */
	fixture(&caps, 16, 8, 12);
	inputs(&in, RECOMP_TIER_AUTO);
	policy_apply(&caps, &in, &pol);
	CHECK(pol.tier == RECOMP_TIER_MID && pol.legacy == 0, "AUTO -> heuristic MID");

	/* 6. strict mode: the diagnostic is computed from the maintained tier-knob registry (INSTR-30 critic 4 P3) */
	inputs(&in, RECOMP_TIER_LEGACY);
	in.strict = 1;
	CHECK(policy_apply(&caps, &in, &pol) == 0, "strict: tier-owned knobs are wired (no 3)");
	CHECK(pol.hard_coded_knobs == 0 && recomp_policy_tier_unwired_knobs() == 0,
	      "strict: registry reports zero unwired knobs");
	CHECK(recomp_policy_tier_registry_size() >= 15, "strict: registry covers the tier table");
	/* and the phase-2 additions default to today's behaviour */
	CHECK(pol.allow_power_throttling == 0 && pol.timer_scope == 0 && pol.present_mmcss == 0 &&
	      pol.present_priority == 0 && pol.guest_affinity == 0 && pol.threads_cap == 0 &&
	      pol.auto_quality == 0 && pol.power_mode == RECOMP_POWERMODE_LEGACY, "phase-2 knobs legacy by default");

	/* 7. adaptive power on battery: no HighQoS pin, no vblank spin (D5 target) */
	fixture(&caps, 16, 8, 12);
	caps.power_source = RECOMP_POWER_BATTERY;
	caps.battery_pct = 55;
	inputs(&in, RECOMP_TIER_LEGACY);
	in.power_adaptive = 1;
	policy_apply(&caps, &in, &pol);
	CHECK(pol.vblank_spin_us == 0 && pol.timer_ms == 1,
	      "adaptive battery: no spin, timer scoped by the caller");
	fixture(&caps, 16, 8, 12);
	caps.power_source = RECOMP_POWER_AC;
	inputs(&in, RECOMP_TIER_LEGACY);
	in.power_adaptive = 1;
	policy_apply(&caps, &in, &pol);
	CHECK(pol.allow_power_throttling == 0 && pol.vblank_spin_us == 200, "adaptive on AC keeps today's throttling/spin");

	/* 8. simulation invariance: a simulated vendor/backend changes no render knob at a fixed tier */
	fixture(&caps, 16, 8, 12);
	sim = caps;
	sim.gpu_vendor[0] = 0;
	strcpy(sim.gpu_vendor, "amd");
	sim.gpu_backend = RECOMP_GPU_SOFTWARE;
	sim.simulated = RECOMP_SIM_VENDOR | RECOMP_SIM_BACKEND;
	inputs(&in, RECOMP_TIER_MID);
	policy_apply(&caps, &in, &pol);
	{
		RecompPolicy pol2;
		policy_apply(&sim, &in, &pol2);
		CHECK(pol.render_scale == pol2.render_scale && pol.frame_history == pol2.frame_history &&
		      pol.gpu_tex_budget_mb == pol2.gpu_tex_budget_mb && pol.shader_cache_cap_mb == pol2.shader_cache_cap_mb,
		      "simulated vendor/backend changes no render knob");
	}

	/* 8b. INSTR-31 phase 2 env contract: RECOMP_POWER_POLICY, RECOMP_THREADS, RECOMP_AUTO_QUALITY */
	fixture(&caps, 16, 8, 12);
	_putenv("RECOMP_POWER_POLICY=performance");
	inputs(&in, RECOMP_TIER_LEGACY);
	CHECK(recomp_policy_from_env(&in) == 0 && in.power_mode == RECOMP_POWERMODE_PERFORMANCE, "env: power performance parsed");
	policy_apply(&caps, &in, &pol);
	CHECK(pol.power_mode == RECOMP_POWERMODE_PERFORMANCE && pol.allow_power_throttling == 0 &&
	      pol.timer_scope == 0 && pol.timer_ms == 1 && pol.legacy == 0,
	      "power performance: no throttling, process timer, not legacy");
	_putenv("RECOMP_POWER_POLICY=balanced");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(pol.power_mode == RECOMP_POWERMODE_BALANCED && pol.allow_power_throttling == 0 && pol.timer_scope == 1 &&
	      pol.vblank_spin_us == 0, "power balanced: scoped timer, no spin");
	_putenv("RECOMP_POWER_POLICY=battery");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(pol.power_mode == RECOMP_POWERMODE_BATTERY && pol.allow_power_throttling == 1 &&
	      pol.timer_scope == 1, "power battery: throttling allowed, scoped timer");
	_putenv("RECOMP_POWER_POLICY=adaptive");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(pol.power_mode == RECOMP_POWERMODE_PERFORMANCE, "power adaptive on AC -> performance");
	fixture(&caps, 16, 8, 12); caps.power_source = RECOMP_POWER_BATTERY;
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(pol.power_mode == RECOMP_POWERMODE_BATTERY, "power adaptive on DC -> battery");
	_putenv("RECOMP_POWER_POLICY=");
	_putenv("RECOMP_THREADS=3");
	fixture(&caps, 16, 8, 12);
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(in.threads == 3 && pol.threads_cap == 3 && pol.legacy == 0, "env: RECOMP_THREADS caps workers");
	_putenv("RECOMP_THREADS=999");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(in.threads == 64, "env: RECOMP_THREADS clamps to 64");
	_putenv("RECOMP_THREADS=");
	_putenv("RECOMP_AUTO_QUALITY=1");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(pol.auto_quality == 1 && pol.legacy == 0 && pol.frame_budget_us == 33333, "env: RECOMP_AUTO_QUALITY on");
	_putenv("RECOMP_AUTO_QUALITY=");
	/* 8c. adoption-candidate mode-aware defaults: fixed clock keeps legacy sleeps; explicit env wins */
	_putenv("RECOMP_CLOCK=fixed");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(in.sleep_explicit == 0 && pol.sleep_policy == RECOMP_SLEEP_LEGACY && pol.sleep_defaulted == 1,
	      "fixed clock -> legacy sleeps by default (gate determinism)");
	CHECK(recomp_policy_deterministic_mode() == 1, "RECOMP_CLOCK=fixed detected as deterministic mode");
	_putenv("RECOMP_SLEEP_POLICY=legacy");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(in.sleep_explicit == 1 && pol.sleep_policy == RECOMP_SLEEP_LEGACY && pol.sleep_defaulted == 0,
	      "explicit legacy sleep wins under the fixed clock");
	_putenv("RECOMP_SLEEP_POLICY=timer");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(in.sleep_explicit == 1 && pol.sleep_policy == RECOMP_SLEEP_TIMER && pol.sleep_defaulted == 0,
	      "explicit timer sleep wins in every mode");
	_putenv("RECOMP_SLEEP_POLICY=");
	_putenv("RECOMP_CLOCK=");
	_putenv("RECOMP_UNPACED=1");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(recomp_policy_deterministic_mode() == 0 && pol.sleep_policy == RECOMP_SLEEP_TIMER,
	      "RECOMP_UNPACED without the fixed clock is real-clock play: timer sleeps (no silent spin path)");
	_putenv("RECOMP_UNPACED=0");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(recomp_policy_deterministic_mode() == 0 && pol.sleep_policy == RECOMP_SLEEP_TIMER,
	      "RECOMP_UNPACED=0 does not select the deterministic legacy-sleep path");
	_putenv("RECOMP_CLOCK=fixed");
	_putenv("RECOMP_UNPACED=0");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(recomp_policy_deterministic_mode() == 1 && pol.sleep_policy == RECOMP_SLEEP_LEGACY,
	      "fixed clock + RECOMP_UNPACED=0 stays deterministic (legacy sleeps)");
	_putenv("RECOMP_UNPACED=");
	_putenv("RECOMP_CLOCK=");
	_putenv("RECOMP_COMMIT=whole");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(in.commit_explicit == 1 && pol.guest_commit_whole == 1 && pol.commit_defaulted == 0,
	      "explicit RECOMP_COMMIT=whole opts out of the reserve default");
	_putenv("RECOMP_COMMIT=reserve");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(in.commit_explicit == 1 && pol.guest_commit_whole == 0 && pol.commit_defaulted == 0,
	      "explicit RECOMP_COMMIT=reserve keeps the lazy arena");
	_putenv("RECOMP_COMMIT=");
	inputs(&in, RECOMP_TIER_MID);
	policy_apply(&caps, &in, &pol);
	CHECK(pol.guest_commit_whole == 0, "an unset commit means reserve in a forced tier too");

	/* the tier's thread caps are bounded by topology (a weak tier never asks for more workers than it has) */
	inputs(&in, RECOMP_TIER_LOW); policy_apply(&caps, &in, &pol);
	CHECK(pol.threads_cap > 0 && pol.threads_cap <= caps.cores_logical, "LOW thread cap <= core count");
	inputs(&in, RECOMP_TIER_HIGH); policy_apply(&caps, &in, &pol);
	CHECK(pol.threads_cap > 0 && pol.threads_cap <= caps.cores_logical, "HIGH thread cap <= core count");

	/* 8d. power-source label and the MMCSS mapping (INSTR-30 critic 4 P7/P16) */
	CHECK(!strcmp(recomp_caps_power_name(RECOMP_POWER_AC), "ac") &&
	      !strcmp(recomp_caps_power_name(RECOMP_POWER_BATTERY), "battery") &&
	      !strcmp(recomp_caps_power_name(RECOMP_POWER_UNKNOWN), "unknown"),
	      "power label: ac/battery/unknown names");
	_putenv("RECOMP_THREAD_POLICY=mmcss");
	inputs(&in, RECOMP_TIER_LEGACY);
	recomp_policy_from_env(&in); policy_apply(&caps, &in, &pol);
	CHECK(pol.thread_policy == RECOMP_THREAD_MMCSS && pol.present_mmcss == 1 && pol.legacy == 0,
	      "RECOMP_THREAD_POLICY=mmcss reaches present_mmcss");
	_putenv("RECOMP_THREAD_POLICY=");

	/* 9. the Windows probe itself: sane values on this machine, tier valid, no assertion about GPU */
	memset(&caps, 0, sizeof caps);
	rc = recomp_caps_probe(&caps);
	printf("caps: platform=%s cores=%u/%u smt=%u ram=%llu MB vram=%llu MB backend=%s power=%s tier=%s probe_rc=%d\n",
	       caps.platform, caps.cores_physical, caps.cores_logical, caps.smt,
	       (unsigned long long)(caps.ram_total_bytes / (1024ull * 1024ull)),
	       (unsigned long long)(caps.vram_total_bytes / (1024ull * 1024ull)),
	       recomp_caps_backend_name(caps.gpu_backend), recomp_caps_power_name(caps.power_source),
	       recomp_caps_tier_name(caps.tier), rc);
	CHECK(caps.cores_logical >= 1 && caps.cores_physical >= 1, "probe: at least one core");
	CHECK(caps.ram_total_bytes > 0, "probe: RAM total present");
	CHECK(caps.size == (uint32_t)sizeof(RecompCaps) && caps.abi == RECOMP_CAPS_ABI, "probe: ABI/size stamped");
	CHECK(caps.tier == RECOMP_TIER_LOW || caps.tier == RECOMP_TIER_MID || caps.tier == RECOMP_TIER_HIGH ||
	      caps.tier == RECOMP_TIER_HANDHELD, "probe: tier resolved");
	CHECK(caps.vram_total_bytes > 0 || (caps.unknown & RECOMP_CAPS_UNKNOWN_GPU),
	      "probe: VRAM probed or explicitly unknown (never silently 0)");
	if (caps.vram_total_bytes > 0)
		CHECK(!(caps.unknown & RECOMP_CAPS_UNKNOWN_GPU), "probe: known VRAM clears the unknown bit");

	if (fails) {
		printf("caps_test: FAIL %d/%d checks\n", fails, checks);
		return 1;
	}
	printf("caps_test: PASS %d/%d checks\n", checks, checks);
	return 0;
}
