/* Isolated event fixtures. Run from a fresh test directory with SDL3. */
#include <assert.h>
#include <stdint.h>
#include <string.h>
typedef struct { uint32_t r[16]; } Cpu;
static uint32_t packet[16], relation = 2;
static uint32_t read_word(uint32_t address) {
    if (address >= 0x100 && address < 0x140) return packet[(address - 0x100) / 4];
    switch (address) {
    case 0x8207bde8: return 0x2000;
    case 0x2000: return 0x3000;
    case 0x2340: return 1;
    case 0x24dc: return 3;
    case 0x433c: return 1;
    case 0x4340: return 2;
    case 0x44dc: return 2;
    case 0x3024: return 0x811a1e5f;
    case 0x3028: return 0x811a1e83;
    case 0x8193337c + 3*32 + 2*4: return relation;
    default: return 0;
    }
}
#define RD32(x) read_word(x)
#define G(x) ((const void *)packet)
#include "../../packs/PCSB00232/codbod_kill_hook.h"
static uint32_t codbod_player_inventory(uint32_t player) { return 0; }
static unsigned codbod_weapon_artwork(const char name[32]) { return 255; }
static int codbod_cheat_heap_pointer(uint32_t address) { return 0; }
static unsigned markers;
void gfx_codbod_kill_marker_trigger(void) { ++markers; }
int codbod_rumble_listening(void) { return 0; }
void codbod_rumble_signal(CodBodRumbleEvent e) { assert(0); }
int main(void) {
    assert(!SDL_GetPathInfo("main", NULL) && !SDL_GetPathInfo("practice", NULL));
    assert(SDL_CreateDirectory("main") && SDL_CreateDirectory("practice"));
    SDL_setenv_unsafe("RECOMP_CODBOD_CHEAT_SESSION","0",1);
    SDL_setenv_unsafe("RECOMP_FS","main",1);
    assert(codbod_read_recorded_kills("main")==0);
    Cpu c = {0};
    c.r[0]=0x100; c.r[9]=0x4000; c.r[13]=0xec;
    packet[0]=0x818f3374; packet[1]=0x13; packet[2]=2; packet[3]=1;
    const unsigned ids[] = {1,2,5,10,22,23,26,28,30,31,34,32,33,38,42,37,UINT32_MAX};
    const char expected[] = "STWERQZkbggmthpxu";
    for (unsigned i=0; i<sizeof ids/sizeof ids[0]; ++i) {
        packet[6]=ids[i];
        assert(codbod_kill_source(0x2000,0x100)==expected[i]);
        recomp_ihook_codbod_confirmed_kill(&c,1);
    }
    packet[7]=1; packet[8]=1;
    recomp_ihook_codbod_confirmed_kill(&c,1);
    packet[3]=99;
    recomp_ihook_codbod_confirmed_kill(&c,1);
    relation=1; /* A friendly casualty must not affect either total. */
    recomp_ihook_codbod_confirmed_kill(&c,1);
    assert(markers==18 && codbod_read_recorded_kills("main")==18);
    c.r[0]=0x12; recomp_ihook_codbod_destroyed_object(&c,0);
    c.r[0]=0x15; recomp_ihook_codbod_destroyed_object(&c,0);
    int64_t counts[256];
    assert(codbod_read_combat("main",counts));
    assert(counts['g']==2 && counts['o']==1 && counts['a']==1 && counts['v']==1);
    assert(SDL_SaveFile("main/" CODBOD_KILL_TOTAL,"33\n",3));
    assert(SDL_SaveFile("main/" CODBOD_KILL_DELTA,"KK",2));
    assert(codbod_read_recorded_kills("main")==53);
    SDL_setenv_unsafe("RECOMP_CODBOD_CHEAT_SESSION","1",1);
    SDL_setenv_unsafe("RECOMP_FS","practice",1);
    SDL_setenv_unsafe("RECOMP_CODBOD_STATS_FS","main",1);
    codbod_combat_event('s',3);
    codbod_combat_event('E',1);
    assert(codbod_read_recorded_kills("practice")==0);
    assert(codbod_read_recorded_kills("main")==54);
    assert(codbod_read_combat("main",counts) && counts['s']==3 && counts['E']==2);
    /* Use the real attribution hook. The two native predicates are independent. */
    c.r[0]=0x100;
    packet[6]=10;
    packet[7]=2;
    packet[8]=5;
    packet[9]=2;
    packet[3]=1;
    recomp_ihook_codbod_confirmed_kill(&c,1); /* friendly */
    relation=2;
    packet[3]=99;
    recomp_ihook_codbod_confirmed_kill(&c,1); /* another actor */
    packet[3]=1;
    packet[9]=1;
    recomp_ihook_codbod_confirmed_kill(&c,1); /* body */
    packet[9]=2;
    packet[8]=4;
    recomp_ihook_codbod_confirmed_kill(&c,1); /* wrong source */
    assert(codbod_read_combat("main",counts) && !counts['j']);
    packet[8]=5;
    recomp_ihook_codbod_confirmed_kill(&c,1);
    assert(codbod_read_combat("main",counts) && counts['j']==1 && counts['E']==5);
    assert(markers==21 && codbod_read_recorded_kills("main")==57);
    assert(codbod_read_recorded_kills("practice")==0);
    puts("PASS combat catalog, hostility, totals, legacy, practice, vehicle events, headshot attribution");
}
