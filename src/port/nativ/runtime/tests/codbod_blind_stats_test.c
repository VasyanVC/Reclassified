/* Compile as standalone C. Exercise the synchronous AI effect hook without a game profile. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct { uint32_t r[16]; } Cpu;
static uint32_t words[2048];
#define RD32(address) words[(address)/4]
static uint32_t local = 0x1000;
static int hostile = 1;
static unsigned flashes, stuns;
static uint32_t codbod_cheat_local_player(void) { return local; }
static int codbod_cheat_is_hostile(uint32_t player, uint32_t actor) {
    return hostile && player && player != actor;
}
static void codbod_combat_event(unsigned char type, unsigned amount) {
    assert(amount == 1 && (type == 'c' || type == 'i'));
    if (type == 'c') ++stuns;
    else ++flashes;
}
#include "../../packs/PCSB00232/codbod_blind_stats.h"

int main(void) {
    Cpu c = {0};
    c.r[1] = 8; c.r[4] = 0x1400; c.r[6] = 0x800; c.r[13] = 0x500;
    RD32(0x1340) = 101;
    RD32(0x1740) = 202;
    RD32(0x800) = 0x818e27f4;
    RD32(0x804) = 0x129;
    RD32(0x808) = 202;
    RD32(0x7bc) = 0x8109d9e9;
    RD32(0x850) = 101;
    recomp_ihook_codbod_ai_stun(&c, 2);
    assert(flashes == 1 && !stuns);
    RD32(0x804) = 0x128;
    recomp_ihook_codbod_ai_stun(&c, 2);
    assert(flashes == 1 && stuns == 1);
    RD32(0x804) = 0x130;
    recomp_ihook_codbod_ai_stun(&c, 2);
    RD32(0x804) = 0x129;
    RD32(0x808) = 101;
    recomp_ihook_codbod_ai_stun(&c, 2);
    c.r[4] = local;
    recomp_ihook_codbod_ai_stun(&c, 2);
    c.r[4] = 0x1400;
    RD32(0x808) = 202;
    hostile = 0;
    recomp_ihook_codbod_ai_stun(&c, 2);
    hostile = 1;
    RD32(0x850) = 303;
    recomp_ihook_codbod_ai_stun(&c, 2);
    RD32(0x850) = 101;
    RD32(0x7bc) = 0;
    recomp_ihook_codbod_ai_stun(&c, 2);
    RD32(0x7bc) = 0x8109d9e9;
    local = 0;
    recomp_ihook_codbod_ai_stun(&c, 2);
    assert(flashes == 1 && stuns == 1);
    puts("PASS tactical AI listener: attribution, event type, recipient, friendly and self exclusions.");
    return 0;
}
