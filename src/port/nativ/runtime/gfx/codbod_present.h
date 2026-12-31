#ifndef CODBOD_PRESENT_H
#define CODBOD_PRESENT_H
#include <stdint.h>

typedef struct { uint32_t base; uint64_t gen; } CodFlip;
typedef struct { CodFlip older, last; int recovering; } CodFlipHistory;

/* Track the two most recent distinct accepted buffers. A repeated address after a genuine draw,
 * transfer or upload gets a new global write serial, even on a camera cut. */
static inline int codbod_stale_flip(CodFlipHistory *h, uint32_t base, uint64_t gen, int eligible) {
    if (!eligible || !base || !gen) {
        *h = (CodFlipHistory){0};
        return 0;
    }
    /* The guest can finish a new write to A before publishing B, then
     * request A after B. Even a changed A is obsolete when its serial
     * lies between the two accepted writes. Limit this to the known pair. */
    const int stale = h->older.base == base && h->older.gen <= gen &&
                      h->last.base != base && h->last.gen > gen;
    if (stale) h->recovering = 1;
    if (stale || (h->recovering && h->last.base == base && h->last.gen == gen))
        return 1;
    h->recovering = 0;
    /* Multiple writes to the front buffer must not evict the other
     * buffer from history during queue recovery. */
    if (h->last.base != base) h->older = h->last;
    h->last = (CodFlip){base, gen};
    return 0;
}
#endif
