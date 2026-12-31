#ifndef NATIV_CODBOD_CUTSCENE_H
#define NATIV_CODBOD_CUTSCENE_H

#include <stdint.h>

enum { CODBOD_LOGOS_HOLD_MS = 1000, CODBOD_MOVIE_HOLD_MS = 2000, CODBOD_CUTSCENE_SKIP_PULSE_MS = 160 };

typedef struct {
    uint64_t owner, held_since, sent_at, last_activity;
    int armed, holding, sent, consume_until_release;
} CodBodCutsceneHold;

typedef struct {
    int visible, consume_cross, send_skip, completed;
    unsigned progress_ms;
} CodBodCutsceneSample;

/* A nonzero owner names a playback session, independent of the window focus. */
static inline CodBodCutsceneSample codbod_cutscene_sample(CodBodCutsceneHold *hold, uint64_t owner,
                                                         int pressed, int enabled, uint64_t now_ms,
                                                         unsigned hold_ms) {
    if (!pressed) hold->consume_until_release = 0;
    if (owner != hold->owner || !enabled) {
        if (owner != hold->owner) hold->last_activity = now_ms;
        hold->owner = owner;
        hold->holding = hold->sent = 0;
        hold->armed = enabled && !pressed;
    }

    if (enabled && pressed && hold->armed) hold->last_activity = now_ms;
    CodBodCutsceneSample result = {
        .visible = owner != 0 && enabled && now_ms - hold->last_activity < 3000,
        .consume_cross = owner != 0 || hold->consume_until_release,
    };
    if (!owner) return result;

    /* A button pressed for playback never falls through to the next screen. */
    if (pressed) hold->consume_until_release = 1;
    if (!enabled) return result;

    if (!pressed) {
        hold->armed = 1;
        hold->holding = 0;
        /* Permit another full hold if playback is still active after the pulse. */
        if (hold->sent && now_ms - hold->sent_at >= CODBOD_CUTSCENE_SKIP_PULSE_MS)
            hold->sent = 0;
    } else if (hold->armed && !hold->sent) {
        if (!hold->holding) {
            hold->held_since = now_ms;
            hold->holding = 1;
        }
        const uint64_t elapsed = now_ms - hold->held_since;
        if (elapsed < hold_ms) {
            result.progress_ms = (unsigned)elapsed;
        } else {
            hold->sent = 1;
            hold->sent_at = now_ms;
            result.completed = 1;
        }
    }

    if (hold->sent) {
        result.progress_ms = hold_ms;
        result.send_skip = now_ms - hold->sent_at < CODBOD_CUTSCENE_SKIP_PULSE_MS;
    }
    return result;
}

#endif
