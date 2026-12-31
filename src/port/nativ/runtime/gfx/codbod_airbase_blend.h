#ifndef CODBOD_AIRBASE_BLEND_H
#define CODBOD_AIRBASE_BLEND_H

#include <stdint.h>

typedef struct {
	uint64_t start;
	float from;
	float target;
} CodbodAirbaseBlend;

/* A zero-initialized blend starts without calibration. Preserve the current gain
 * when a new lightmap changes the target in the middle of a transition. */
static inline float codbod_airbase_blend_gain(CodbodAirbaseBlend *blend, uint64_t frame,
		unsigned span, float wanted) {
	if (!blend->target) {
		blend->start = frame;
		blend->from = blend->target = 1.0f;
	}
	const uint64_t age = frame - blend->start;
	float gain = blend->target;
	if (age < span) {
		const float t = (float)age / (float)span;
		gain = blend->from + (blend->target - blend->from) * t * t * (3.0f - 2.0f * t);
	}
	if (blend->target != wanted) {
		blend->start = frame;
		blend->from = gain;
		blend->target = wanted;
	}
	return gain;
}

#endif
