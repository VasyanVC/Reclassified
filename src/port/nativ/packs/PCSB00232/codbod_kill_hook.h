#include "codbod_region.h"
#ifndef CODBOD_KILL_HOOK_H
#define CODBOD_KILL_HOOK_H

#include <stdio.h>
#include <stdlib.h>
#include "../../runtime/ui/codbod_rumble.h"
#define CODBOD_RECORD_KILLS
#include "../../runtime/core/codbod_kill_count.h"
#undef CODBOD_RECORD_KILLS

extern void gfx_codbod_kill_marker_trigger(void);

static uint32_t codbod_player_inventory(uint32_t player);
static unsigned codbod_weapon_artwork(const char name[32]);
static int codbod_cheat_heap_pointer(uint32_t address);

/* Offline weapon catalog (0x810c3734, 47 entries). The native statistics
 * listener at 0x810d1176 reads event+0x18. Keep the serialized HUD IDs stable
 * even though the game catalog orders sidearms and sniper entries differently. */
static unsigned char codbod_kill_source(uint32_t player, uint32_t event) {
    const uint32_t kind = RD32(event + 0x1cu), source = RD32(event + 0x20u);
    const uint32_t item = RD32(event + 0x18u);
    if (kind == 1 && source == 1) return 'a';
    static const char catalog[] = "aSTUVW" "ABCDEFGHIJKLMNOPRQ" "XYZ" "u" "kk" "b"
                                  "gmtgggxh" "uuu" "p" "u" "a" "t" "u";
    if (item < 47) return catalog[item];
    /* The guest falls back to inventory at 0x810d12e0 when no item was
     * supplied. Only do that for immediate local direct hits. Never use
     * the currently selected item for a delayed explosion. */
    if (item != UINT32_MAX || kind != 2 || source != 5 || !(RD32(event + 0x14u) & 0x10u))
        return 'u';
    const uint32_t inventory = codbod_player_inventory(player);
    if (!inventory || RD32(inventory + 0xcu) != 7) return 'u';
    const uint32_t weapons = RD32(inventory + 0x10u);
    if (!codbod_cheat_heap_pointer(weapons) || RD32(weapons + 0xcu) != 12u) return 'u';
    const uint32_t selected = RD32(weapons);
    if (selected >= 12) return 'u';
    const uint32_t entry = weapons + 0x14u + selected * 0x40u;
    if (!RD32(entry) || !RD32(entry + 0x34u) || RD32(entry + 0x24u) || RD32(entry + 0x28u))
        return 'u';
    char name[33] = {0};
    memcpy(name, G(entry + 4), 32);
    const unsigned art = codbod_weapon_artwork(name);
    return art < 23 ? (unsigned char)('A' + art) : 'u';
}

/* The game's offline object-destruction listener resolves the destroyed
 * object at 0x810d1fd6. Its type at +0x3d0 selects the car statistic. */
void recomp_ihook_codbod_destroyed_object(Cpu *c, int reg) {
    if (reg != 0 || (RD32(0x820c2b80u) & 0xffu)) return;
    if (c->r[0] == 0x12u) codbod_combat_event('v', 1);
}

/* Run after the native lethal event has been filled and before it is sent to
 * both the global and actor listeners. The event credits the resolved owner's
 * actor ID, including owned projectiles, independently of the damage event. */
void recomp_ihook_codbod_confirmed_kill(Cpu *c, int reg) {
    (void)reg;
    const uint32_t event = c->r[0];
    const uint32_t victim = c->r[9];
    const int audit = getenv("RECOMP_CODBOD_KILL_MARKER_AUDIT") != NULL;
    if (audit && event == c->r[13] + 0x14u)
        fprintf(stderr, "CoD-BOD kill event: type=%#x vtable=%#x victim=%#x owner=%#x\n",
                RD32(event + 4u), RD32(event), RD32(event + 8u), RD32(event + 0xcu));
    if (!victim || event != c->r[13] + 0x14u || RD32(event) != CODBOD_RO(0x818f3374u) ||
        RD32(event + 4u) != 0x13u || !(RD32(victim + 0x33cu) & 1u)) return;

    const uint32_t killer_id = RD32(event + 0xcu);
    const uint32_t victim_id = RD32(event + 8u);
    if (!victim_id || RD32(victim + 0x340u) != victim_id) return;

    const uint32_t slot = RD32(0x8207c270u);
    if (slot >= 8u) return;
    const uint32_t player = RD32(0x8207bde8u + slot * 0x90u);
    if (audit && player)
        fprintf(stderr, "CoD-BOD kill credit: local=%#x victim=%#x killer=%#x\n", RD32(player + 0x340u), victim_id, killer_id);
    if (!player || player == victim || !RD32(player + 0x340u)) return;

    /* Offline friendliness and hostility dispatch through +0x24 and +0x28.
     * The player overrides delegate to the base faction table in this mode. */
    const uint32_t relations = RD32(player);
    const uint32_t mode = RD32(0x820c2b80u) & 0xffu;
    if (mode || !relations) return;
    const uint32_t is_friendly = RD32(relations + 0x24u);
    const uint32_t is_hostile = RD32(relations + 0x28u);
    if (audit)
        fprintf(stderr, "CoD-BOD kill allegiance: mode=%u table=%#x hostile=%#x friendly=%#x\n",
                mode, relations, is_hostile, is_friendly);
    if (!((is_friendly == 0x8119bb2du && is_hostile == 0x8119bb8du) ||
          (is_friendly == 0x811a1e5fu && is_hostile == 0x811a1e83u))) return;
    const uint32_t player_faction = RD32(player + 0x4dcu);
    const uint32_t victim_faction = RD32(victim + 0x4dcu);
    if (player_faction >= 8u || victim_faction >= 8u) return;
    const uint32_t relation = RD32(0x8193337cu + player_faction * 32u + victim_faction * 4u);
    if (audit) fprintf(stderr, "CoD-BOD kill factions: local=%u victim=%u flags=%#x\n", player_faction, victim_faction, relation);
    if ((relation & 3u) != 2u) return;

    if (RD32(player + 0x340u) != killer_id) {
        codbod_combat_event('o', 1);
        return;
    }

    /* The lethal event copies the damage descriptor's class and source.
     * A close-range knife attack is (1, 1), distinct from bullets and explosives. */
    if (codbod_rumble_listening() && RD32(event + 0x1cu) == 1u && RD32(event + 0x20u) == 1u)
        codbod_rumble_signal(CODBOD_RUMBLE_KNIFE_HIT);
    codbod_combat_event(codbod_kill_source(player, event), 1);
    /* The native listener tests both fields at 0x810d13d6..0x810d13e6
     * before updating the headshot count and streak. This extra marker
     * describes the same elimination and never contributes to its total. */
    if (RD32(event + 0x24u) == 2u && RD32(event + 0x20u) == 5u)
        codbod_combat_event('j', 1);
    gfx_codbod_kill_marker_trigger();
}

#endif
