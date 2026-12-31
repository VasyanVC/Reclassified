#include "codbod_cutscene.h"
#include <assert.h>

int main(void) {
    CodBodCutsceneHold state = {0};
    for (unsigned session = 1; session <= 2; session++) {
        unsigned duration = session == 1 ? CODBOD_LOGOS_HOLD_MS : CODBOD_MOVIE_HOLD_MS;
        unsigned start = session * 10000;
#define SAMPLE(t, down) codbod_cutscene_sample(&state, session, down, 1, start + (t), duration)
        assert(SAMPLE(0, 0).visible);
        assert(SAMPLE(2999, 0).visible);
        assert(!SAMPLE(3000, 0).visible);
        assert(SAMPLE(3100, 1).visible);
        assert(!SAMPLE(3200, 0).progress_ms);
        assert(!SAMPLE(6200, 0).visible);
        assert(SAMPLE(6300, 1).visible);
        assert(!SAMPLE(6300 + duration - 1, 1).send_skip);
        assert(SAMPLE(6300 + duration, 1).completed);
        assert(!SAMPLE(6310 + duration, 0).completed);
#undef SAMPLE
    }
    return 0;
}
