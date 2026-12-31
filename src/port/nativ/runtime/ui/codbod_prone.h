#ifndef CODBOD_PRONE_H
#define CODBOD_PRONE_H
#include <stdint.h>

/* Drive the native button, never the actor. A hold enters prone via crouch.
 * Coming back up needs two distinct presses with a release between them.
 * Wait for the actual movement controller before sending the second one. */
typedef struct {
    uint64_t deadline, released;
    enum { PR_IDLE, PR_DOWN, PR_UP, PR_WAIT, PR_STAND } phase;
} CodBodProne;

static inline int codbod_prone_tick(CodBodProne *p, uint64_t now, uint64_t sample,
                                   int allowed, int pressed) {
    unsigned state = sample & 255;
    uint64_t stamp = sample >> 8;
    if (!allowed || !stamp || (now > stamp && now-stamp > 250000) || state > 7 || state == 3) {
        p->phase = PR_IDLE;
        return 0;
    }
    if (now >= p->deadline) p->phase = PR_IDLE;
    if (pressed && p->phase == PR_IDLE && state <= 2) {
        p->phase = state == 2 ? PR_UP : PR_DOWN;
        p->deadline = now + 1200000;
    }
    switch (p->phase) {
    case PR_DOWN:
        if (state != 2 && state != 6) return 1;
        break;
    case PR_UP:
        if (state == 2) return 1;
        if (state == 7 || state == 1) {
            p->phase = PR_WAIT;
            p->released = stamp;
            return 0;
        }
        break;
    case PR_WAIT:
        if (state == 7 || (state == 1 && stamp <= p->released)) return 0;
        if (state != 1) break;
        p->phase = PR_STAND;
        p->deadline = now + 140000;
        return 1;
    case PR_STAND:
        if (state == 1) return 1;
        break;
    default: break;
    }
    p->phase = PR_IDLE;
    return 0;
}
#endif
