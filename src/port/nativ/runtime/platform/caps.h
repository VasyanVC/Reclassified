/*
 * caps.h - INSTR-31 P0 draft: the portable capability contract.
 *
 * One POD struct, queried once per start and never mutated afterwards; one platform
 * implementation per OS (caps_win32.c now; caps_posix.c/caps_macos.c/caps_switch.c are design
 * only). This header is deliberately freestanding: <stdint.h> and <stddef.h> only, no stdio, no
 * OS types, no allocation - it must pass `clang -fsyntax-only -ffreestanding` for
 * aarch64-unknown-linux-gnu, aarch64-none-elf, armv7a-none-eabi and the two Windows GNU targets
 * (P0 compile evidence; no port is claimed).
 *
 * Contract:
 *  - every field is a snapshot; a value that could not be queried is 0 and its bit is recorded in
 *    `unknown` (or the enum stays *_UNKNOWN), so "0" is never silently guessed;
 *  - an unknown or incomplete capability resolves to the LOW tier (conservative), except a
 *    hand-held device, which is always HANDHELD;
 *  - simulation (RECOMP_SIM_*) replaces policy inputs only and must record itself in `simulated`;
 *    it never changes rendered output at a fixed render scale;
 *  - the runtime's historical default is LEGACY: the tier/power call sites read these values only when a
 *    tier or a power/quality/thread arm is explicitly selected (tier != LEGACY / legacy == 0). One
 *    documented exception exists (INSTR-30 Amendment A1.2): the sleep policy and the guest commit policy
 *    are mode-aware by default (timer/reserve), because the root adopted them for the candidate tuple.
 *
 * INSTR-31 section 2.1 / report/instr31/research.md section 5.
 */
#ifndef ATIV_CAPS_H
#define ATIV_CAPS_H

#include <stddef.h>
#include <stdint.h>

#define RECOMP_CAPS_ABI 1u

/* Capability groups whose bits are 0 when a field could not be queried. */
enum {
	RECOMP_CAPS_UNKNOWN_CPU = 1u << 0,
	RECOMP_CAPS_UNKNOWN_RAM = 1u << 1,
	RECOMP_CAPS_UNKNOWN_GPU = 1u << 2,
	RECOMP_CAPS_UNKNOWN_POWER = 1u << 3,
	RECOMP_CAPS_UNKNOWN_DISPLAY = 1u << 4
};

/* ISA flags: a policy hint only; the baseline build never requires anything beyond the
 * toolchain default (RECOMP_CPU=generic stays the ship recipe). */
enum {
	RECOMP_ISA_SSE3 = 1u << 0,
	RECOMP_ISA_SSSE3 = 1u << 1,
	RECOMP_ISA_SSE4_1 = 1u << 2,
	RECOMP_ISA_SSE4_2 = 1u << 3,
	RECOMP_ISA_AVX = 1u << 4,
	RECOMP_ISA_AVX2 = 1u << 5,
	RECOMP_ISA_AVX512F = 1u << 6,
	RECOMP_ISA_NEON = 1u << 7,
	RECOMP_ISA_ARM_V8 = 1u << 8
};

typedef enum RecompGpuBackend {
	RECOMP_GPU_UNKNOWN = 0,
	RECOMP_GPU_VULKAN = 1,
	RECOMP_GPU_D3D12 = 2,
	RECOMP_GPU_METAL = 3,
	RECOMP_GPU_DEKO3D = 4,   /* Switch homebrew: compile-time shaders, no Vulkan driver */
	RECOMP_GPU_SOFTWARE = 5
} RecompGpuBackend;

typedef enum RecompPowerSource {
	RECOMP_POWER_UNKNOWN = 0,
	RECOMP_POWER_AC = 1,
	RECOMP_POWER_BATTERY = 2
} RecompPowerSource;

typedef enum RecompPresentMode {
	RECOMP_PRESENT_VSYNC = 0,   /* the only mode SDL3 guarantees (P02) */
	RECOMP_PRESENT_MAILBOX = 1,
	RECOMP_PRESENT_IMMEDIATE = 2
} RecompPresentMode;

typedef enum RecompTier {
	RECOMP_TIER_LEGACY = 0,   /* reproduce today's code exactly: the default */
	RECOMP_TIER_LOW = 1,
	RECOMP_TIER_MID = 2,
	RECOMP_TIER_HIGH = 3,
	RECOMP_TIER_HANDHELD = 4,
	RECOMP_TIER_AUTO = 5      /* heuristic from the capabilities */
} RecompTier;

typedef enum RecompThreadPolicy {
	RECOMP_THREAD_LEGACY = 0,
	RECOMP_THREAD_IDEAL = 1,
	RECOMP_THREAD_MMCSS = 2
} RecompThreadPolicy;

/* Adoption candidate (INSTR-30 final pass): the sleep policy, promoted from platform_win32.c's private
 * enum into the resolved policy so the deterministic-mode default is decided in one place. The values
 * mirror platform_win32.c's SLEEPP_*: legacy = the pre-INSTR-27 sub-1 ms SwitchToThread spin; hybrid =
 * a bounded spin then the high-resolution timer; timer = block on the timer at once (one yield first). */
typedef enum RecompSleepPolicy {
	RECOMP_SLEEP_LEGACY = 0,
	RECOMP_SLEEP_HYBRID = 1,
	RECOMP_SLEEP_TIMER = 2
} RecompSleepPolicy;

/* INSTR-31 phase 1/2: the energy/thread policy skeleton (RECOMP_POWER_POLICY). Legacy is today's
 * unconditional HighQoS (no power throttling) + timeBeginPeriod(1) for the process lifetime. */
typedef enum RecompPowerMode {
	RECOMP_POWERMODE_LEGACY = 0,     /* today: throttling denied, 1 ms timer held for the process, vblank spin as coded */
	RECOMP_POWERMODE_PERFORMANCE = 1, /* throttling denied, 1 ms timer held, MMCSS present thread when RECOMP_MMCSS=games */
	RECOMP_POWERMODE_BALANCED = 2,    /* throttling denied while running, 1 ms timer scoped to running, no vblank spin */
	RECOMP_POWERMODE_BATTERY = 3      /* throttling allowed (EcoQoS), timer scoped, no spin; the DC arm */
} RecompPowerMode;

typedef struct RecompCaps {
	uint32_t abi;                 /* RECOMP_CAPS_ABI */
	uint32_t size;                /* sizeof(RecompCaps): a stale caller sees a mismatch */
	char platform[16];            /* "windows", "linux", "macos", "switch" */
	char cpu_vendor[16];          /* "AuthenticAMD", "GenuineIntel", "" when unknown */
	char cpu_name[64];
	uint32_t cores_physical;
	uint32_t cores_logical;
	uint32_t smt;                 /* 1 when the logical count exceeds the physical one */
	uint32_t hybrid;              /* 1 when cores report different efficiency classes */
	uint32_t isa_flags;           /* RECOMP_ISA_* */
	uint64_t ram_total_bytes;
	uint64_t ram_available_bytes;
	uint64_t commit_limit_bytes;  /* RAM + pagefile/swap, 0 when the OS does not expose one */
	uint32_t cache_l1_kb;
	uint32_t cache_l2_kb;
	uint32_t cache_l3_kb;
	int32_t gpu_backend;          /* RecompGpuBackend */
	char gpu_name[64];
	char gpu_vendor[16];
	char gpu_driver[32];
	uint64_t vram_total_bytes;    /* 0 = unknown or unified memory: never assumed */
	uint32_t present_modes;       /* bit 0 VSYNC, bit 1 MAILBOX, bit 2 IMMEDIATE */
	uint32_t refresh_hz;          /* 0 when unknown */
	int32_t power_source;         /* RecompPowerSource */
	int32_t battery_pct;          /* 0..100, -1 when there is no battery */
	int32_t handheld;             /* 1 = handheld-class device (never inferred on x86) */
	int32_t reserved0;            /* keep the struct naturally aligned */
	uint32_t unknown;             /* RECOMP_CAPS_UNKNOWN_* */
	uint32_t simulated;           /* RECOMP_SIM_* keys applied (bit mask, see policy.c) */
	int32_t tier;                 /* RecompTier, filled by the resolver */
} RecompCaps;

/* Platform implementation (one per OS), declared here so policy.c and tests stay portable.
 * Returns 0 when the snapshot is complete enough to resolve a tier, -1 when it is partial
 * (unknown fields are still filled with their conservative values). */
int recomp_caps_probe(RecompCaps *caps);

/* Platform-neutral helpers (policy.c) */
void recomp_caps_zero(RecompCaps *caps);
int recomp_caps_tier_from(const RecompCaps *caps);          /* heuristic; unknown -> LOW */
const char *recomp_caps_tier_name(int tier);
const char *recomp_caps_backend_name(int gpu_backend);
const char *recomp_caps_power_name(int power_source);
/* Apply the RECOMP_SIM_* forced overrides to a probed snapshot (records RecompCaps.simulated).
 * Platform-neutral: getenv only. Returns the bit mask of the overrides applied. */
uint32_t recomp_caps_apply_sim(RecompCaps *caps);

/* Simulation bits recorded in RecompCaps.simulated (RECOMP_SIM_* forced overrides). */
enum {
	RECOMP_SIM_CORES = 1u << 0,
	RECOMP_SIM_HYBRID = 1u << 1,
	RECOMP_SIM_RAM = 1u << 2,
	RECOMP_SIM_VRAM = 1u << 3,
	RECOMP_SIM_VENDOR = 1u << 4,
	RECOMP_SIM_BACKEND = 1u << 5,
	RECOMP_SIM_BATTERY = 1u << 6
};

/*
 * Resource policy: the tier table's knobs, resolved once from the capabilities plus the
 * RECOMP_* overrides. The tier/power defaults are PROVISIONAL and - per binding contract C2 - unset
 * means legacy for the tier/power/thread knobs. Tier-table fields are consumed only when the tier is
 * not LEGACY (a non-tier opt-in such as RECOMP_COMMIT=reserve, RECOMP_THREADS or RECOMP_AUTO_QUALITY
 * must not activate the tier table while tier == LEGACY - INSTR-30 critic 2 I-02).
 *
 * Adoption candidate exception (INSTR-30 final pass, INSTR-30 Amendment A1.2): two fields get
 * mode-aware defaults instead of "today": the sleep policy (timer for windowed real-clock play, legacy
 * in a deterministic test/fixed-clock run) and the guest commit policy (reserve, i.e. lazy commit, with
 * RECOMP_COMMIT=whole as the explicit opt-out). An explicit RECOMP_SLEEP_POLICY / RECOMP_COMMIT value
 * always wins, in every mode.
 */
typedef struct RecompPolicyInputs {
	int tier;             /* RECOMP_TIER: RecompTier; LEGACY when unset */
	int strict;           /* RECOMP_TIER_STRICT=1 */
	int power_adaptive;   /* RECOMP_POWER_POLICY=adaptive */
	int commit_reserve;   /* RECOMP_COMMIT: 1 = reserve/whole policy value (default reserve) */
	int commit_explicit;  /* 1 = the user set RECOMP_COMMIT (wins over the adoption default) */
	int sleep_policy;     /* RECOMP_SLEEP_POLICY: RecompSleepPolicy; meaningful when sleep_explicit */
	int sleep_explicit;   /* 1 = the user set RECOMP_SLEEP_POLICY (wins in every mode) */
	int timer_ms;         /* RECOMP_TIMER_MS, 0 = unset */
	int thread_policy;    /* RECOMP_THREAD_POLICY: RecompThreadPolicy */
	int mmcss_games;      /* RECOMP_MMCSS=games */
	int startup_ts;       /* RECOMP_STARTUP_TS=1 */
	int caps_log;         /* RECOMP_CAPS_LOG=1 */
	int power_mode;       /* RECOMP_POWER_POLICY resolved: RecompPowerMode */
	int auto_quality;     /* RECOMP_AUTO_QUALITY=1 */
	int threads;          /* RECOMP_THREADS=n, 0 = unset */
} RecompPolicyInputs;

typedef struct RecompPolicy {
	int tier;                    /* resolved RecompTier */
	int legacy;                  /* 1 = every tier/power knob is today's value (the sleep/commit
	                              * adoption defaults are separate fields, see below) */
	int sleep_policy;            /* RecompSleepPolicy resolved: timer in play, legacy under a fixed clock */
	int sleep_defaulted;         /* 1 = the mode-aware default was used, 0 = explicit RECOMP_SLEEP_POLICY */
	int commit_defaulted;        /* 1 = reserve by default, 0 = explicit RECOMP_COMMIT */
	int render_scale;            /* target x per axis */
	int frame_history;           /* presents kept for the F5 post-mortem */
	uint32_t gpu_tex_budget_mb;
	uint32_t soft_texcache_mb;
	uint32_t shader_cache_cap_mb;  /* 0 = no cap (today) */
	uint32_t gpu_build_workers;    /* 0 = the code's own ncpu*2/3 cap 8 */
	uint32_t decode_workers;       /* 0 = the code's own */
	uint32_t fetch_bbox_workers;   /* 0 = the code's own */
	uint32_t gxp_scan_threads;     /* 0 = the code's own */
	int guest_commit_whole;      /* 1 = whole 4 GiB commit first (today), 0 = reserve-only */
	uint32_t timer_ms;           /* timeBeginPeriod request; 0 = none */
	uint32_t vblank_spin_us;
	int present_mode;            /* RecompPresentMode */
	int thread_policy;           /* RecompThreadPolicy */
	int mmcss_games;
	int startup_ts;
	int caps_log;
	uint32_t hard_coded_knobs;   /* knobs still hard-coded in the runtime: strict diagnostic */
	/* INSTR-31 phase 1/2 additions (all legacy-preserving) */
	int power_mode;              /* RecompPowerMode */
	int allow_power_throttling;  /* 1 = leave EcoQoS to Windows (today: 0 = deny) */
	int timer_scope;             /* 0 = process lifetime (today), 1 = only while the guest runs */
	int present_mmcss;           /* 1 = register the present/display thread with MMCSS "Games" */
	int present_priority;        /* 0 none (today), 1 = above normal for the present/display thread */
	int guest_affinity;          /* 0 none (today), 1 = round-robin ideal processor for guest threads */
	uint32_t threads_cap;        /* RECOMP_THREADS / tier: process-wide worker cap, 0 = uncapped */
	int auto_quality;            /* 0 off (today) */
	uint32_t frame_budget_us;    /* the tier's frame budget (33333 at the 30 fps target) */
	uint32_t post_aa;            /* 1 = FXAA after the frame (today's default), 0 = none: only when settings/env don't say */
	uint32_t post_sharpen_pct;   /* CAS sharpening percent (today 35), 0 = none: only when settings/env don't say */
} RecompPolicy;

/* Parse the RECOMP_* policy environment once; 0 always (invalid values fall back to legacy). */
int recomp_policy_from_env(RecompPolicyInputs *in);
/* Resolve capabilities + inputs into one policy snapshot.
 * Returns 0, or 3 when RECOMP_TIER_STRICT=1 and another tier-derived knob is still hard-coded. */
int policy_apply(const RecompCaps *caps, const RecompPolicyInputs *in, RecompPolicy *out);
int recomp_policy_resolve(const RecompCaps *caps, const RecompPolicyInputs *in, RecompPolicy *out);

/* INSTR-31 phase 1/2: the process policy snapshot. Probed once (main.c calls the init before any worker
 * thread exists; a late caller gets the same values). Never NULL. `legacy` == 1 means every call site must
 * keep today's behaviour. */
const RecompPolicy *recomp_runtime_policy(void);
const RecompCaps *recomp_runtime_caps(void);
void recomp_runtime_policy_init(void);
void recomp_runtime_policy_reset(void);   /* tests only */
const char *recomp_policy_power_name(int mode);
const char *recomp_policy_sleep_name(int policy);
uint32_t recomp_policy_thread_count(uint32_t want);
/* Strict diagnostic (V9/T8): the maintained tier-knob registry (INSTR-30 critic 4 P3). size = number of
 * tier-table knobs the resolver fills; unwired = entries still lacking a consumer. policy_apply() returns 3
 * with RECOMP_TIER_STRICT=1 when unwired > 0. This is a maintained table, not an automatic proof. */
uint32_t recomp_policy_tier_registry_size(void);
uint32_t recomp_policy_tier_unwired_knobs(void);

/* Adoption candidate (INSTR-30 final pass): 1 when this process is a deterministic test/fixed-clock run
 * -- RECOMP_CLOCK=fixed (the vitarecomp test/check harness and the pack route). RECOMP_UNPACED alone is
 * NOT a trigger: display.c's unpaced() requires the fixed clock too, so a real-clock RECOMP_UNPACED
 * (including RECOMP_UNPACED=0) stays on the timer default. The sleep-policy default reads this: legacy
 * sleeps inside a deterministic run (so the fixed-clock gate never depends on host wake latency), timer
 * sleeps for windowed play. It reads the environment each call; the resolver calls it once. */
int recomp_policy_deterministic_mode(void);

#endif /* ATIV_CAPS_H */
