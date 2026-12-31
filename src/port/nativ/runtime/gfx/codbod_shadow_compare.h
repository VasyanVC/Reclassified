#ifndef CODBOD_SHADOW_COMPARE_H
#define CODBOD_SHADOW_COMPARE_H

#include <math.h>
#include <stdint.h>

static inline int codbod_shadow_compare_arm(uint64_t frame, uint64_t first, uint64_t last) {
    if (frame < first || frame > last) return -1;
    return (int)((frame - first) & 1u);
}

/* 0.1 is the guest limit. 0.25 tests whether the existing depth gate
 * rejects valid neighbours along a receding surface. */
static inline uint16_t codbod_shadow_compare_threshold(int arm) {
    return arm == 1 ? 0x3400u : 0x2e66u;
}

static inline unsigned codbod_cascade_bias_codes(unsigned cascade) {
    return cascade == 1 ? 96u : 0u;
}

static inline int codbod_wall_shadow_offsets_match(float left, float high, float right,
        float width, float height) {
    return fabsf(width) > 0.0001f && fabsf(width) < 0.02f &&
        fabsf(height) > 0.0001f && fabsf(height) < 0.02f &&
        left == -0.5f * width && right == 0.5f * width && high == 2.0f * height;
}
#endif
