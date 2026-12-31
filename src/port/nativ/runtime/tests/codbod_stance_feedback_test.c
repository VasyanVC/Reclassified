#include <assert.h>
#include "codbod_stance_feedback.h"

static unsigned pose(uint32_t signal) { return (signal >> CODQ_POSTURE_SHIFT) & 3; }
static unsigned skin(uint32_t signal) { return (signal >> CODQ_STANCE_CHARACTER_SHIFT) & 3; }
static unsigned alpha(uint32_t signal) { return (signal >> CODQ_STANCE_ALPHA_SHIFT) & 255; }

int main(void) {
    CodBodBadgeHistory history = {0};
    const uint32_t gear = CODQ_PLAYING | CODQ_LETHAL | CODQ_TACTICAL | CODQ_KNIFE;
    const uint32_t all = gear | CODQ_THROWBACK | CODQ_STEADY | CODQ_MODULE | CODQ_NVG | CODQ_WEAPON | CODQ_STREAK;
    assert(codbod_display_badges(&history, all | CODQ_INTERACT | CODQ_NVG_ACTIVE, 1000000) ==
           (all | CODQ_INTERACT | CODQ_NVG_ACTIVE));
    for (unsigned i = 1; i <= 4; ++i)
        assert(codbod_display_badges(&history, 0, 1000000 + i * 16667) == all);
    assert(!codbod_display_badges(&history, 0, 1100000));
    assert(codbod_display_badges(&history, gear, 1200000) == gear);
    assert(codbod_display_badges(&history, gear ^ CODQ_LETHAL, 1216667) == gear);
    assert(codbod_display_badges(&history, gear ^ CODQ_LETHAL, 1300000) == (gear ^ CODQ_LETHAL));
    const uint32_t crouch = CODQ_PLAYING | (2u << CODQ_POSTURE_SHIFT) |
        (CODBOD_STANCE_CIA << CODQ_STANCE_CHARACTER_SHIFT) | (255u << CODQ_STANCE_ALPHA_SHIFT);
    assert(codbod_display_badges(&history, crouch, 1500000) == crouch);
    uint32_t held = codbod_display_badges(&history, 0, 1550000);
    assert(pose(held) == 2 && skin(held) == CODBOD_STANCE_CIA && alpha(held) > 0 && alpha(held) < 255);
    assert(!codbod_display_badges(&history, 0, 1600000));
    uint32_t signal;
    for (unsigned rate = 30; rate <= 60; rate += 30) {
        CodBodStanceFeedback state = {0};
        assert(!codbod_stance_feedback(&state, 1000, 6, 1, 1));
        for (unsigned frame = 0; frame <= rate; ++frame) {
            signal = codbod_stance_feedback(&state, 1100 + 1000 * frame / rate, 6, 2, 1);
            assert((frame != rate) == (pose(signal) == 2));
            if (frame < rate) assert(skin(signal) == CODBOD_STANCE_MASON);
        }
        assert(!codbod_stance_feedback(&state, 3000, 6, 2, 1));
    }

    CodBodStanceFeedback state = {0};
    assert(!codbod_stance_feedback(&state, 100, 11, 1, 1));
    signal = codbod_stance_feedback(&state, 200, 11, 2, 1);
    assert(pose(signal) == 2 && skin(signal) == CODBOD_STANCE_WOODS && alpha(signal) == 255);
    assert(pose(codbod_stance_feedback(&state, 217, 11, 2, 0)) == 2);
    assert(!codbod_stance_feedback(&state, 218, 0, 0, 0));
    assert(pose(codbod_stance_feedback(&state, 233, 11, 2, 1)) == 2);
    signal = codbod_stance_feedback(&state, 400, 11, 3, 1);
    assert(pose(signal) == 3 && alpha(signal) == 255);
    signal = codbod_stance_feedback(&state, 600, 11, 1, 1);
    assert(pose(signal) == 1 && alpha(signal) == 255);
    assert(alpha(codbod_stance_feedback(&state, 1520, 11, 0, 1)) == 128);
    assert(!codbod_stance_feedback(&state, 1600, 11, 1, 1));
    assert(!codbod_stance_feedback(&state, 1610, 6, 2, 1));
    assert(pose(codbod_stance_feedback(&state, 1620, 6, 1, 1)) == 1);
    assert(!codbod_stance_feedback(&state, 2000, 6, 1, 0));
    assert(!codbod_stance_feedback(&state, 2010, 6, 2, 1));

    /* A transition reports its destination on the first frame. The settled
     * sample has the same pose and does not restart the one-second timer. */
    CodBodStanceFeedback early = {0};
    assert(!codbod_stance_feedback(&early, 1000, 11, 2, 1));
    signal = codbod_stance_feedback(&early, 1017, 11, 3, 1);
    assert(pose(signal) == 3 && alpha(signal) == 255);
    assert(pose(codbod_stance_feedback(&early, 1333, 11, 3, 1)) == 3);
    assert(early.until_ms == 2017);
    assert(!codbod_stance_feedback(&early, 2017, 11, 3, 1));
    signal = codbod_stance_feedback(&early, 2034, 11, 2, 1);
    assert(pose(signal) == 2 && alpha(signal) == 255);
    assert(pose(codbod_stance_feedback(&early, 2350, 11, 2, 1)) == 2);
    assert(early.until_ms == 3034);
    assert(codbod_stance_skin(0) == CODBOD_STANCE_CIA);
    assert(codbod_stance_skin(63) == CODBOD_STANCE_CIA);
    assert(codbod_stance_skin(16) == CODBOD_STANCE_CIA);
    assert(!codbod_stance_feedback(&state, 4000, 16, 1, 1));
    for (unsigned next = 2; next <= 4; ++next) {
        const unsigned target = next == 4 ? 1 : next;
        signal = codbod_stance_feedback(&state, 4000 + 100 * next, 16, target, 1);
        assert(pose(signal) == target && skin(signal) == CODBOD_STANCE_CIA && alpha(signal) == 255);
        assert(!(signal & (CODQ_INTERACT | CODQ_NVG_ACTIVE)));
    }
    assert(!codbod_stance_feedback(&state, 5400, 16, 1, 1));
    assert(!codbod_stance_feedback(&state, 5500, 0, 2, 1));
    assert(skin(codbod_stance_feedback(&state, 5600, 0, 1, 1)) == CODBOD_STANCE_CIA);
    assert(skin(codbod_stance_feedback(&state, 5700, 0, 2, 1)) == CODBOD_STANCE_CIA);
    assert(skin(codbod_stance_feedback(&state, 5800, 0, 3, 1)) == CODBOD_STANCE_CIA);
    CodBodBadgeHistory scope = {0};
    const uint32_t scoped = gear | CODQ_STEADY;
    assert(codbod_display_badges(&scope, scoped, 1) == scoped);
    assert(codbod_display_badges(&scope, scoped | CODQ_INLINE_BREATH, 1000) == gear);
    assert(codbod_display_badges(&scope, 0, 17000) == gear);
    assert(codbod_display_badges(&scope, scoped, 34000) == scoped);
    assert(codbod_display_badges(&scope, scoped | CODQ_INLINE_BREATH, 51000) == gear);
    assert(!codbod_display_badges(&scope, 0, 160000));
    return 0;
}
