#include <assert.h>
#include "../ui/codbod_prone.h"

int main(void) {
    CodBodProne p = {0};
    uint64_t t = 1000000;
#define STEP(state, enabled, edge) (t+=16667, codbod_prone_tick(&p,t,(t<<8)|(state),enabled,edge))
    assert(!STEP(0,0,1));
    assert(!STEP(0,1,0));
    assert(STEP(0,1,1));
    assert(STEP(4,1,0));
    assert(STEP(1,1,0));
    assert(!STEP(6,1,0));
    assert(!STEP(2,1,0));
    assert(STEP(2,1,1));
    assert(!STEP(7,1,0));
    assert(!STEP(7,1,0));
    assert(STEP(1,1,0));
    assert(!STEP(5,1,0));
    assert(!STEP(0,1,0));
    assert(STEP(1,1,1));
    assert(!STEP(1,0,0));
    assert(!STEP(1,1,0));
    assert(STEP(0,1,1));
    t+=1500000;
    assert(!STEP(0,1,0));
    assert(!STEP(255,1,1));
    assert(!codbod_prone_tick(&p,t,(t-300000)<<8,1,1));
    return 0;
}
