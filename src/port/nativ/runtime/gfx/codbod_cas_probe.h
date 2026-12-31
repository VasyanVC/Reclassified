#ifndef CODBOD_CAS_PROBE_H
#define CODBOD_CAS_PROBE_H

#include <stdint.h>

enum { CODBOD_CAS_PROBE_PHASE_FRAMES = 48 };

static inline int codbod_cas_probe_arm(uint64_t frame, uint64_t first) {
    if (frame < first) return -1;
    const uint64_t phase = (frame - first) / CODBOD_CAS_PROBE_PHASE_FRAMES;
    return phase < 3 ? (int)(phase & 1u) : -1;
}

static inline float codbod_cas_probe_amount(float sharp, int arm, float limit) {
    return arm == 1 && sharp > limit ? limit : sharp;
}

#endif
