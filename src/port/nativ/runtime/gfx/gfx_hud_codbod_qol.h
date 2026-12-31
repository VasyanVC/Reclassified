/* Collect the optional labels from the same buffer as their native HUD. */
#include "codbod_stance_feedback.h"
#include "codbod_rumble.h"

static int codbod_qol_equipment, codbod_qol_weapon, codbod_qol_posture;
static struct {
	uint32_t target, signals, throwback_touch;
} codbod_qol_buffers[8];
static uint32_t codbod_qol_presented;
static uint64_t codbod_qol_throwback;
static uint64_t codbod_qol_player;
static CodBodStanceFeedback codbod_stance;
static uint64_t codbod_weapon_sample, codbod_weapon_until;
enum { CODBOD_WEAPON_FEEDBACK_MS = 2000 };

void gfx_codbod_record_weapon_slots(unsigned first, unsigned second, unsigned active, int event) {
	const uint64_t time = plat_now_us() / 1000;
	const uint32_t slots = (first & 255u) | ((second & 255u) << 8) | ((active & 255u) << 16);
	__atomic_store_n(&codbod_weapon_sample, (time << 24) | slots, __ATOMIC_RELEASE);
	if (event != CODBOD_WEAPONS_SAMPLE)
		__atomic_store_n(&codbod_weapon_until, event == CODBOD_WEAPONS_SWITCHED ?
		                 time + CODBOD_WEAPON_FEEDBACK_MS : 0, __ATOMIC_RELEASE);
}

void gfx_codbod_refresh_weapon_feedback(void) {
	const uint64_t now = plat_now_us() / 1000;
	const uint64_t sample = __atomic_load_n(&codbod_weapon_sample, __ATOMIC_ACQUIRE);
	if ((sample >> 24) && now - (sample >> 24) <= 300 && ((sample >> 16) & 255) < 2)
		__atomic_store_n(&codbod_weapon_until, now + CODBOD_WEAPON_FEEDBACK_MS, __ATOMIC_RELEASE);
}

uint32_t gfx_codbod_weapon_slots(void) {
	const uint64_t until = __atomic_load_n(&codbod_weapon_until, __ATOMIC_ACQUIRE);
	const uint64_t sample = __atomic_load_n(&codbod_weapon_sample, __ATOMIC_ACQUIRE);
	const uint64_t now = plat_now_us() / 1000;
	if (!sample || now - (sample >> 24) > 300) return 0x00ffffffu;
	return ((uint32_t)sample & 0x00ffffffu) | (codbod_feedback_opacity(now,until) << 24);
}

uint32_t gfx_codbod_qol_signals(void) {
	return __atomic_load_n(&codbod_qol_presented, __ATOMIC_ACQUIRE);
}

int gfx_codbod_throwback_touch(int *x, int *y) {
	const uint64_t presented = __atomic_load_n(&codbod_qol_throwback, __ATOMIC_ACQUIRE);
	const uint32_t touch = (uint32_t)presented;
	const uint32_t presented_ms = presented >> 32;
	if (!touch || (uint32_t)(plat_now_us() / 1000) - presented_ms > 125) return 0;
	*x = touch & 0xffffu;
	*y = touch >> 16;
	return 1;
}

void gfx_codbod_qol_state(int posture, unsigned mission) {
	const uint64_t state = ((plat_now_us() / 1000) << 8) | ((mission & 63u) << 2) |
	                       (unsigned)(posture >= 1 && posture <= 3 ? posture : 0);
	__atomic_store_n(&codbod_qol_player, state, __ATOMIC_RELAXED);
}

static void codbod_qol_note_touch(uint32_t signal, uint32_t touch) {
	const uint32_t target = scene_target.data;
	if (!target) return;
	/* Only the final guest-size HUD draws call this function. Allow the
	 * display thread to consume an older swap buffer than the one under draw. */
	const unsigned count = sizeof codbod_qol_buffers / sizeof *codbod_qol_buffers;
	unsigned vacant = count;
	for (unsigned i = 0; i < count; ++i) {
		if (!codbod_qol_buffers[i].target && vacant == count) vacant = i;
		if (codbod_qol_buffers[i].target == target) {
			codbod_qol_buffers[i].signals |= signal;
			if (touch) codbod_qol_buffers[i].throwback_touch = touch;
			return;
		}
	}
	if (vacant < count) {
		codbod_qol_buffers[vacant].target = target;
		codbod_qol_buffers[vacant].signals = signal;
		codbod_qol_buffers[vacant].throwback_touch = touch;
	}
}

static void codbod_qol_note(uint32_t signal) {
	codbod_qol_note_touch(signal, 0);
}

void gfx_codbod_inline_breath(void) {
	codbod_qol_note(CODQ_INLINE_BREATH);
}

static void codbod_nvg_rumble(uint32_t signals) {
	static int baseline, active, candidate, samples;
	if (!(signals & CODQ_PLAYING)) {
		baseline = samples = 0;
		return;
	}
	const int mask = (signals & CODQ_NVG_ACTIVE) != 0;
	if (!samples || candidate != mask) {
		candidate = mask;
		samples = 1;
	} else if (samples == 1) {
		samples = 2;
		if (baseline && candidate != active) codbod_rumble_signal(CODBOD_RUMBLE_NVG);
		active = candidate;
		baseline = 1;
	}
}

static void codbod_qol_present(uint32_t base) {
	uint32_t signals = 0, touch = 0;
	for (unsigned i = 0; i < sizeof codbod_qol_buffers / sizeof *codbod_qol_buffers; ++i) {
		if (codbod_qol_buffers[i].target != base) continue;
		signals |= codbod_qol_buffers[i].signals;
		touch = codbod_qol_buffers[i].throwback_touch;
		codbod_qol_buffers[i].target = codbod_qol_buffers[i].signals = codbod_qol_buffers[i].throwback_touch = 0;
	}
	if (!(signals & CODQ_PLAYING)) signals = touch = 0;
	codbod_nvg_rumble(signals);
	const uint64_t now = touch || codbod_qol_posture ? plat_now_us() / 1000 : 0;
	if (codbod_qol_posture) {
		const uint64_t sample = __atomic_load_n(&codbod_qol_player, __ATOMIC_RELAXED);
		const uint64_t sample_ms = sample >> 8;
		const uint32_t stance = codbod_stance_feedback(&codbod_stance, now, (sample >> 2) & 63u,
			now - sample_ms <= 250 ? sample & 3u : 0, (signals & CODQ_PLAYING) != 0);
		signals |= stance;
	}
	__atomic_store_n(&codbod_qol_throwback, touch ? (now << 32) | touch : 0, __ATOMIC_RELEASE);
	const uint32_t previous = __atomic_exchange_n(&codbod_qol_presented, signals, __ATOMIC_ACQ_REL);
	static int trace = -1;
	if (trace < 0) trace = getenv("RECOMP_CODBOD_QOL_TRACE") != NULL;
	if (trace && ((signals ^ previous) & ~(255u << CODQ_STANCE_ALPHA_SHIFT)))
		fprintf(stderr, "codbod qol: target=%08x signals=%08x at_ms=%llu\n", base, signals, (unsigned long long)now);
}
