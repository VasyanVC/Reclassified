#include "codbod_region.h"
#ifndef CODBOD_CHEAT_GAMEPLAY_H
#define CODBOD_CHEAT_GAMEPLAY_H

#include <math.h>
#include <stdatomic.h>
#include <string.h>
#include "../../runtime/net/net.h"
#include "../../runtime/ui/codbod_rumble.h"

enum {
    CODBOD_CHEAT_HEALTH = 1,
    CODBOD_CHEAT_AMMO = 2,
    CODBOD_CHEAT_TRACE = 4,
    CODBOD_CHEAT_ONEHIT = 8,
    CODBOD_CHEAT_GRENADES = 16,
    CODBOD_CHEAT_TACTICAL = 32,
    CODBOD_CHEAT_QUIET_ENEMIES = 64,
    CODBOD_CHEAT_ALLIES = 128,
    CODBOD_CHEAT_PRECISION = 256
};

static int codbod_cheat_env_on(const char *name) {
    const char *value = getenv(name);
    return value && value[0] == '1' && value[1] == '\0';
}

static int codbod_gameplay_cheats(void) {
    static atomic_int cached = -1;
    int options = atomic_load_explicit(&cached, memory_order_relaxed);
    if (options < 0) {
        options = 0;
        if (codbod_cheat_env_on("RECOMP_CODBOD_CHEAT_SESSION")) {
            if (codbod_cheat_env_on("RECOMP_CODBOD_CHEAT_PRECISION")) options |= CODBOD_CHEAT_PRECISION;
            if (codbod_cheat_env_on("RECOMP_CODBOD_CHEAT_ALLIES")) options |= CODBOD_CHEAT_ALLIES;
            if (codbod_cheat_env_on("RECOMP_CODBOD_CHEAT_HEALTH")) options |= CODBOD_CHEAT_HEALTH;
            if (codbod_cheat_env_on("RECOMP_CODBOD_CHEAT_AMMO")) options |= CODBOD_CHEAT_AMMO;
            if (codbod_cheat_env_on("RECOMP_CODBOD_CHEAT_TRACE")) options |= CODBOD_CHEAT_TRACE;
            if (codbod_cheat_env_on("RECOMP_CODBOD_CHEAT_ONEHIT")) options |= CODBOD_CHEAT_ONEHIT;
            if (codbod_cheat_env_on("RECOMP_CODBOD_CHEAT_GRENADES")) options |= CODBOD_CHEAT_GRENADES;
            if (codbod_cheat_env_on("RECOMP_CODBOD_CHEAT_TACTICAL")) options |= CODBOD_CHEAT_TACTICAL;
            if (codbod_cheat_env_on("RECOMP_CODBOD_CHEAT_QUIET_ENEMIES")) options |= CODBOD_CHEAT_QUIET_ENEMIES;
        }
        atomic_store_explicit(&cached, options, memory_order_relaxed);
    }
#ifdef MOSAIC_PRACTICE
    extern int mosaic_practice(int);
    return mosaic_practice(options);
#else
    return options;
#endif
}

static int codbod_cheat_heap_pointer(uint32_t address) {
    return address >= 0x10000000u && address < 0x80000000u && (address & 3u) == 0;
}

/* Apply the game's authored cheat branches only to the local player actor.
 * Leave the global command-line flags and every other actor untouched. */
static uint32_t codbod_cheat_local_player(void) {
    if (net_online() || (RD32(0x820c2b80u) & 0xffu) != 0u) return 0;
    const uint32_t slot = RD32(0x8207c270u);
    if (slot >= 8u) return 0;

    const uint32_t player = RD32(0x8207bde8u + slot * 0x90u);
    if (!codbod_cheat_heap_pointer(player) || RD32(player) != CODBOD_RO(0x818de8b0u) ||
        !(RD32(player + 0x33cu) & 1u) || RD32(player + 0x340u) == 0u) return 0;

    const uint32_t control = RD32(player + 0x56cu);
    if (!codbod_cheat_heap_pointer(control) || RD32(control) != CODBOD_RO(0x818df0d0u) ||
        RD32(control + 0x1cu) != player) return 0;
    return player;
}

static int codbod_precision_local(const Cpu *c, const char *event) {
    const int options = codbod_gameplay_cheats();
    if (!(options & CODBOD_CHEAT_PRECISION) || !c->r[5] || c->r[5] != codbod_cheat_local_player()) return 0;
    if (options & CODBOD_CHEAT_TRACE)
        fprintf(stderr, "codbod precision: %s frame=%llu\n", event, (unsigned long long)display_frames());
    return 1;
}

/* Cancel only the new local camera impulse (q7) before it is added to q0.
 * Leave aim input, existing movement, animation and controller feedback alone. */
void recomp_ihook_codbod_precision_recoil(Cpu *c, int reg) {
    (void)reg;
    if (!codbod_precision_local(c, "recoil")) return;
    for (int i = 28; i < 32; ++i) c->vfp.f[i] = 0.0f;
}

/* Both branches of the final stance-dependent spread selection must yield
 * zero, including the value written back to the current shot state. */
void recomp_ihook_codbod_precision_spread(Cpu *c, int reg) {
    (void)reg;
    if (!codbod_precision_local(c, "spread")) return;
    c->vfp.f[0] = c->vfp.f[20] = c->vfp.f[21] = 0.0f;
}

static int codbod_cheat_has_relation(uint32_t player, uint32_t actor, uint32_t relation) {
    if (!player || actor == player || !codbod_cheat_heap_pointer(actor) ||
        RD32(actor) != CODBOD_RO(0x818de8b0u) || !(RD32(actor + 0x33cu) & 1u) || RD32(actor + 0x340u) == 0u) return 0;
    const uint32_t from = RD32(player + 0x4dcu), to = RD32(actor + 0x4dcu);
    return from < 8u && to < 8u && (RD32(0x8193337cu + from * 32u + to * 4u) & 3u) == relation;
}

static int codbod_cheat_is_hostile(uint32_t player, uint32_t actor) {
    return codbod_cheat_has_relation(player, actor, 2u);
}

/* The offline faction table uses bit 0 for friendly and bit 1 for hostile.
 * Require explicit friendship. Neutral actors and other game modes pass through. */
static int codbod_protected_ally(int options, uint32_t player, uint32_t actor) {
    if (!(options & CODBOD_CHEAT_ALLIES) || !player || actor == player) return 0;
    const unsigned mission = codbod_current_operation();
    return mission >= 1u && mission <= 10u && codbod_cheat_has_relation(player, actor, 1u);
}

/* The magazine debit sees the positive round count in r0, consumption in
 * r1, and the firing weapon in r4. Its owner must match the local actor. */
void recomp_ihook_codbod_rumble_shot(Cpu *c, int reg) {
    if (reg != 1 || !c->r[0] || c->r[0] > 999u || !c->r[1] || c->r[1] > 32u ||
        !codbod_cheat_heap_pointer(c->r[4])) return;
    const uint32_t player = codbod_cheat_local_player();
    if (player && RD32(c->r[4] + 0x510u) == RD32(player + 0x340u)) {
        codbod_combat_event('s', c->r[1]);
        codbod_rumble_signal(CODBOD_RUMBLE_SHOT);
    }
}

/* The offline reload event has moved rounds into the clip and debited the reserve.
 * The native transfer returns early for a full clip or an empty reserve. */
void recomp_ihook_codbod_rumble_reload(Cpu *c, int reg) {
    const uint32_t weapon = c->r[0];
    if (reg != 12 || c->r[14] != 0x810a5181u ||
        !c->r[4] || !codbod_cheat_heap_pointer(weapon)) return;
    const uint32_t player = codbod_cheat_local_player();
    if (player && RD32(weapon + 0x510u) == RD32(player + 0x340u))
        {
        codbod_combat_event('l', 1);
        codbod_rumble_signal(CODBOD_RUMBLE_RELOAD);
    }
}

static void codbod_cheat_trace_once(int options, const char *operation, uint32_t player,
                                   atomic_flag *logged) {
    if (!(options & CODBOD_CHEAT_TRACE) || atomic_flag_test_and_set_explicit(logged, memory_order_relaxed)) return;
    fprintf(stderr, "codbod cheat: %s frame=%llu player=%08x health=%.3f\n",
            operation, (unsigned long long)display_frames(), (unsigned)player, rdf(player + 0x660u));
}

void fn_8119b418(Cpu *c);

static uint32_t codbod_cheat_resolve_actor(const Cpu *c, uint32_t entity_id) {
    if (!entity_id) return 0;
    Cpu lookup = *c;
    lookup.r[0] = entity_id;
    fn_8119b418(&lookup);
    return lookup.stop ? 0u : lookup.r[0];
}

/* Preserve the enemy actor. Take the normal "weapon not ready" return
 * before its queued shot reaches projectile creation. */
void recomp_ihook_codbod_cheat_quiet_enemy_fire(Cpu *c, int reg) {
    (void)reg;
    const int options = codbod_gameplay_cheats();
    if (!(options & CODBOD_CHEAT_QUIET_ENEMIES) || (c->c && !c->z) ||
        !codbod_cheat_heap_pointer(c->r[0]) || !(RD32(c->r[0] + 0x33cu) & 0x20u)) return;
    const uint32_t player = codbod_cheat_local_player();
    if (!player) return;
    const uint32_t owner_id = RD32(c->r[0] + 0x510u);
    if (owner_id == RD32(player + 0x340u) ||
        !codbod_cheat_is_hostile(player, codbod_cheat_resolve_actor(c, owner_id))) return;
    c->c = 1;
    c->z = 0;
    static atomic_flag logged = ATOMIC_FLAG_INIT;
    codbod_cheat_trace_once(options, "hostile-fire-veto", player, &logged);
}

static void codbod_cheat_veto_hostile_shot(Cpu *c, uint32_t shooter) {
    const int options = codbod_gameplay_cheats();
    if (!(options & CODBOD_CHEAT_QUIET_ENEMIES)) return;
    const uint32_t player = codbod_cheat_local_player();
    if (codbod_cheat_is_hostile(player, shooter)) {
        c->z = 1;
        static atomic_flag logged = ATOMIC_FLAG_INIT;
        codbod_cheat_trace_once(options, "hostile-shot-veto", player, &logged);
    }
}

void recomp_ihook_codbod_cheat_quiet_ai_gun(Cpu *c, int reg) {
    if (reg == 9) codbod_cheat_veto_hostile_shot(c, c->r[9]);
}

void recomp_ihook_codbod_cheat_quiet_ballistic(Cpu *c, int reg) {
    if (reg == 8) codbod_cheat_veto_hostile_shot(c, c->r[8]);
}

/* After the 0x811a235e flag load, CBNZ r0 selects the native damage veto. */
void recomp_ihook_codbod_cheat_player_damage(Cpu *c, int reg) {
    const int options = codbod_gameplay_cheats();
    if (reg != 0 || !(options & (CODBOD_CHEAT_HEALTH | CODBOD_CHEAT_QUIET_ENEMIES | CODBOD_CHEAT_ALLIES)) || c->r[0] != 0u) return;
    const uint32_t player = codbod_cheat_local_player();
    if (codbod_protected_ally(options, player, c->r[6])) {
        c->r[0] = 1u;
        static atomic_flag ally_logged = ATOMIC_FLAG_INIT;
        codbod_cheat_trace_once(options, "ally-damage-veto", player, &ally_logged);
        return;
    }
    if (!player || c->r[6] != player || !(options & (CODBOD_CHEAT_HEALTH | CODBOD_CHEAT_QUIET_ENEMIES))) return;
    if (!(options & CODBOD_CHEAT_HEALTH)) {
        /* This predicate reads the attacker entity ID from the same descriptor. */
        const uint32_t event = c->r[4];
        if (!codbod_cheat_heap_pointer(event) ||
            !codbod_cheat_is_hostile(player, codbod_cheat_resolve_actor(c, RD32(event)))) return;
    }
    c->r[0] = 1u;
    static atomic_flag logged = ATOMIC_FLAG_INIT;
    codbod_cheat_trace_once(options, "damage-veto", player, &logged);
}

/* After the 0x811a2b3a flag load, CBNZ r0 selects the native lethal-hit veto. */
void recomp_ihook_codbod_cheat_player_death(Cpu *c, int reg) {
    const int options = codbod_gameplay_cheats();
    if (reg != 0 || !(options & (CODBOD_CHEAT_HEALTH | CODBOD_CHEAT_ALLIES)) || c->r[0] != 0u) return;
    const uint32_t player = codbod_cheat_local_player();
    if (!player || !((options & CODBOD_CHEAT_HEALTH) && c->r[9] == player) &&
        !codbod_protected_ally(options, player, c->r[9])) return;
    c->r[0] = 1u;
    static atomic_flag logged = ATOMIC_FLAG_INIT;
    codbod_cheat_trace_once(options, "death-veto", player, &logged);
}

/* The native lethal path has validated the death and set the actor flag. */
void recomp_ihook_codbod_rumble_player_death(Cpu *c, int reg) {
    if (reg != 0) return;
    const uint32_t player = codbod_cheat_local_player();
    if (player && c->r[9] == player) {
        codbod_combat_event('d', 1);
        codbod_rumble_signal(CODBOD_RUMBLE_DEATH);
    }
}

/* The single-player result screen consumes this status once. One means defeat. */
void recomp_ihook_codbod_rumble_mission_defeat(Cpu *c, int reg) {
    if (reg == 2 && c->r[2] == 1u) {
        codbod_combat_event('f', 1);
        codbod_rumble_signal(CODBOD_RUMBLE_DEFEAT);
    }
}

/* Placement validation returns true in the commit state, separately from the preview. */
void recomp_ihook_codbod_rumble_sentry_placed(Cpu *c, int reg) {
    (void)reg;
    if (!c->r[0]) return;
    const uint32_t player = codbod_cheat_local_player();
    if (player && c->r[5] == player && RD32(c->r[4] + 0xb14u) == 0x1au)
        {
        codbod_combat_event('e', 1);
        codbod_rumble_signal(CODBOD_RUMBLE_EQUIPMENT);
    }
}

/* The accessory-activated event was delivered for the actor in r5. */
void recomp_ihook_codbod_rumble_accessory_activated(Cpu *c, int reg) {
    (void)reg;
    if (!codbod_rumble_listening()) return;
    const uint32_t player = codbod_cheat_local_player();
    if (player && c->r[5] == player) codbod_rumble_signal(CODBOD_RUMBLE_EQUIPMENT);
}

/* Resolve the local override before the explicit finite (2) branch, which
 * bypasses the global infinite-ammo flag. Only the transient mode changes. */
void recomp_ihook_codbod_cheat_infinite_ammo(Cpu *c, int reg) {
    const int options = codbod_gameplay_cheats();
    if (reg != 2 || !(options & CODBOD_CHEAT_AMMO) || !c->r[4]) return;
    const uint32_t player = codbod_cheat_local_player();
    if (!player || !RD32(player + 0x340u) ||
        RD32(c->r[4] + 0x510u) != RD32(player + 0x340u)) return;
    // Only the committed shot calls from 0x811b321c. Other callers query
    // capacity or inventory. Infinite ammo skips the finite debit hook entirely.
    if (c->r[14] == 0x811b3221u)
        codbod_rumble_signal(CODBOD_RUMBLE_SHOT);
    c->r[2] = 1u;
    static atomic_flag logged = ATOMIC_FLAG_INIT;
    codbod_cheat_trace_once(options, "infinite-ammo", player, &logged);
}

/* The virtual damage calculator has already applied the actor's vetoes at
 * 0x811a6f1e. The normal subtraction and lethal-event path consume s0 next.
 * The native close-range knife event already uses the lethal-event path. */
void recomp_ihook_codbod_cheat_one_hit(Cpu *c, int reg) {
    const int options = codbod_gameplay_cheats();
    const float damage = c->vfp.f[0];
    if (reg == 7 && isfinite(damage) && damage > 0.0f) {
        const uint32_t player = codbod_cheat_local_player();
        if (codbod_protected_ally(options, player, c->r[4])) {
            c->vfp.f[0] = 0.f;
            return;
        }
        if (player && c->r[4] == player) {
            if ((options & CODBOD_CHEAT_QUIET_ENEMIES) && codbod_cheat_is_hostile(player, c->r[5])) {
                c->vfp.f[0] = 0.f;
                return;
            }
            codbod_rumble_signal(CODBOD_RUMBLE_HIT);
        }
    }
    if (reg != 7 || !(options & CODBOD_CHEAT_ONEHIT) || !isfinite(damage) || damage <= 0.0f) return;

    const uint32_t player = codbod_cheat_local_player();
    const uint32_t victim = c->r[4];
    const uint32_t descriptor = c->r[6];
    if (!player || c->r[5] != player || player == victim || !codbod_cheat_heap_pointer(victim) ||
        !codbod_cheat_heap_pointer(descriptor) || RD32(descriptor) != RD32(player + 0x340u) ||
        RD32(descriptor + 0x7cu) != 2u || RD32(descriptor + 0x80u) != 5u ||
        !(RD32(descriptor + 0x94u) & 0x10u)) return;

    if (RD32(victim) != CODBOD_RO(0x818de8b0u) || !(RD32(victim + 0x33cu) & 1u) ||
        RD32(victim + 0x340u) == 0u || (RD32(victim + 0x634u) & 3u) ||
        RD32(victim + 0x674u) != 0u) return;

    const uint32_t player_faction = RD32(player + 0x4dcu);
    const uint32_t victim_faction = RD32(victim + 0x4dcu);
    if (player_faction >= 8u || victim_faction >= 8u ||
        (RD32(0x8193337cu + player_faction * 32u + victim_faction * 4u) & 3u) != 2u) return;

    const float health = rdf(victim + 0x660u);
    if (!isfinite(health) || health < 1.0f || health > 1000000.0f || damage > health) return;
    c->vfp.f[0] = health + 1.0f;
    static atomic_flag logged = ATOMIC_FLAG_INIT;
    if ((options & CODBOD_CHEAT_TRACE) && !atomic_flag_test_and_set_explicit(&logged, memory_order_relaxed))
        fprintf(stderr, "codbod cheat: one-hit frame=%llu victim=%08x health=%.3f damage=%.3f applied=%.3f\n",
                (unsigned long long)display_frames(), (unsigned)RD32(victim + 0x340u), health, damage, c->vfp.f[0]);
}

static int codbod_cheat_equipment_option(uint32_t record) {
    const char *name = (const char *)G(record + 4u);
    if (memcmp(name, "proj_fragGrenade", sizeof("proj_fragGrenade")) == 0 ||
        memcmp(name, "proj_semtex", sizeof("proj_semtex")) == 0 ||
        memcmp(name, "proj_bouncingBettyGrenade", sizeof("proj_bouncingBettyGrenade")) == 0)
        return CODBOD_CHEAT_GRENADES;
    if (memcmp(name, "proj_flashbangGrenade", sizeof("proj_flashbangGrenade")) == 0 ||
        memcmp(name, "proj_concussionGrenade", sizeof("proj_concussionGrenade")) == 0)
        return CODBOD_CHEAT_TACTICAL;
    return 0;
}

void fn_811dadae(Cpu *c);

static uint32_t codbod_player_inventory(uint32_t player) {
    if (!player) return 0;
    const uint32_t inventory = RD32(RD32(player + 0x56cu) + 0x1a64u);
    return codbod_cheat_heap_pointer(inventory) && RD32(inventory) == CODBOD_RO(0x818e0a78u) &&
           RD32(inventory + 8u) == player ? inventory : 0;
}

static unsigned codbod_weapon_artwork(const char name[32]) {
    /* The original single-player loadout order matches the weapon art sheet. */
    static const char *const names[] = {
        "commando", "galil", "m16", "m14", "ak47", "famas", "mp5k", "uzi",
        "ak74u", "pp90", "stakeout", "spas12", "striker", "rpk", "m60", "stoner63",
        "dragunov", "l96a1", "asp", "skorpion", "python", "cz75", "mac11", "strela3",
        "chinalake", "rpg", "knife", "crossbow",
    };
    if (memcmp(name, "wep_", 4)) return 255;
    for (unsigned i = 0; i < sizeof names / sizeof *names; ++i) {
        const size_t size = strlen(names[i]);
        size_t n = 0;
        while (n < size && (name[4+n] | 32) == names[i][n]) ++n;
        if (n == size && (name[n+4] == 0 || name[n+4] == '_')) return i;
    }
    return 255;
}

static void codbod_report_weapon_slots(void) {
    if (!settings_int("codbod_hud_weapon_slots", 1)) return;
    const uint32_t player = codbod_cheat_local_player();
    const uint32_t inventory = codbod_player_inventory(player);
    if (!inventory || RD32(inventory + 0xcu) != 7u) return;
    const uint32_t weapons = RD32(inventory + 0x10u);
    if (!codbod_cheat_heap_pointer(weapons) || RD32(weapons + 0xcu) != 12u) return;

    static uint32_t previous_player, previous_level, keys[2], last_sample;
    static unsigned previous_active = 255;
    const uint32_t owner = RD32(player + 0x340u), level = RD32(0x82099904u);
    const int reset = owner != previous_player || level != previous_level;
    if (reset) {
        previous_player = owner;
        previous_level = level;
        keys[0] = keys[1] = 0;
        previous_active = 255;
    }
    const unsigned selected_record = RD32(weapons);
    uint32_t records[2] = {0, 0};
    for (unsigned i = 0; i < 12; ++i) {
        const uint32_t entry = weapons + 0x14u + i * 0x40u;
        /* Category zero holds weapons. Subslot one is the dedicated knife. */
        if (!RD32(entry) || !RD32(entry + 0x34u) ||
            RD32(entry + 0x24u) != 0 || RD32(entry + 0x28u) != 0) continue;
        if (i == selected_record) records[0] = entry;
        else if (!records[1]) records[1] = entry;
        else if (!records[0] && selected_record >= 12) records[0] = entry;
    }
    const uint32_t current[] = {records[0] ? RD32(records[0]) : 0, records[1] ? RD32(records[1]) : 0};
    const int reversed = (keys[0] && keys[0] == current[1]) || (keys[1] && keys[1] == current[0]);
    keys[0] = current[reversed];
    keys[1] = current[!reversed];
    const unsigned before = previous_active;
    if (records[0] && selected_record < 12) previous_active = reversed;
    char names[2][33] = {{0}, {0}};
    if (records[reversed]) memcpy(names[0], G(records[reversed] + 4u), 32);
    if (records[!reversed]) memcpy(names[1], G(records[!reversed] + 4u), 32);
    const unsigned first = codbod_weapon_artwork(names[0]), second = codbod_weapon_artwork(names[1]);
    const int event = reset ? CODBOD_WEAPONS_RESET :
        before < 2 && before != previous_active ? CODBOD_WEAPONS_SWITCHED : CODBOD_WEAPONS_SAMPLE;
    gfx_codbod_record_weapon_slots(first, second, previous_active, event);
    const uint32_t encoded = first | (second << 8) | (previous_active << 16);
    if (encoded != last_sample && getenv("RECOMP_CODBOD_SLOT_TRACE"))
        fprintf(stderr, "codbod weapons: frame=%llu first=%u:%s second=%u:%s active=%u\n",
                (unsigned long long)display_frames(), first, names[0], second, names[1], previous_active);
    last_sample = encoded;
}

static uint32_t codbod_insert_equipment(const Cpu *c, uint32_t inventory, const char *name) {
    const uint32_t stack = (c->r[13] - 40u) & ~7u;
    if (!codbod_cheat_heap_pointer(stack)) return 0;
    /* Native signature: inventory, category, subslot, C string, activate. */
    Cpu call = *c;
    call.r[13] = stack;
    WR32(stack, 0);
    memset(G(stack + 8u), 0, 32);
    memcpy(G(stack + 8u), name, strlen(name));
    call.r[0] = inventory;
    call.r[1] = 1u;
    call.r[2] = 0u;
    call.r[3] = stack + 8u;
    fn_811dadae(&call);
    return call.stop ? 0u : call.r[0];
}

/* The local player camera runs after its inventory and authored loadout are ready. */
static void codbod_grant_practice_equipment(const Cpu *c) {
    const int options = codbod_gameplay_cheats() & (CODBOD_CHEAT_GRENADES | CODBOD_CHEAT_TACTICAL);
    if (!options) return;
    const uint32_t player = codbod_cheat_local_player();
    const uint32_t inventory = codbod_player_inventory(player);
    if (!inventory || RD32(inventory + 0xcu) != 7u) return;
    const uint32_t bank = RD32(inventory + 0x10u);
    if (!codbod_cheat_heap_pointer(bank) || RD32(bank + 0x320u) != 12u) return;
    uint32_t existing[2] = {0, 0};
    for (unsigned i = 0; i < 12; ++i) {
        const uint32_t record = bank + 0x328u + i * 0x40u;
        if (RD32(record + 0x24u) != 1u) continue;
        const int kind = codbod_cheat_equipment_option(record);
        if (kind == CODBOD_CHEAT_GRENADES) existing[0] = record;
        if (kind == CODBOD_CHEAT_TACTICAL) existing[1] = record;
    }
    const char *const names[] = {"proj_fragGrenade", "proj_flashbangGrenade"};
    const int kinds[] = {CODBOD_CHEAT_GRENADES, CODBOD_CHEAT_TACTICAL};
    for (unsigned i = 0; i < 2; ++i) {
        if (!(options & kinds[i])) continue;
        uint32_t record = existing[i];
        if (!record) record = codbod_insert_equipment(c, inventory, names[i]);
        if (record < bank + 0x328u || record >= bank + 0x628u ||
            ((record - bank - 0x328u) & 0x3fu) ||
            RD32(record + 0x24u) != 1u || codbod_cheat_equipment_option(record) != kinds[i]) continue;
        if (existing[i] && RD32(record + 0x34u)) continue;
        WR32(record + 0x34u, 4u);
        if (codbod_gameplay_cheats() & CODBOD_CHEAT_TRACE)
            fprintf(stderr, "codbod cheat: starting %s stock=4 frame=%llu\n", names[i],
                    (unsigned long long)display_frames());
    }
}

/* The native throw debit resolves the actor, equipment and an actual use.
 * Report the throw before optionally preserving the stock in offline practice. */
static void codbod_equipment_debit(Cpu *c, int options, uint32_t owner, uint32_t record,
                                       uint32_t native_inventory) {
    const uint32_t player = codbod_cheat_local_player();
    if (!player || owner != player || !codbod_cheat_heap_pointer(record)) return;
    const uint32_t inventory = codbod_player_inventory(player);
    if (!inventory || (native_inventory && native_inventory != inventory)) return;

    const int kind = codbod_cheat_equipment_option(record);
    const uint32_t stock = RD32(record + 0x34u);
    if (!stock || stock > 255u || c->r[0] != stock - 1u) return;
    if (kind == CODBOD_CHEAT_GRENADES) codbod_rumble_signal(CODBOD_RUMBLE_GRENADE_THROW);
    else if (kind == CODBOD_CHEAT_TACTICAL) codbod_rumble_signal(CODBOD_RUMBLE_FLASH_THROW);
    if (!(kind & options)) return;
    c->r[0] = stock;

    static atomic_flag frag_logged = ATOMIC_FLAG_INIT, tactical_logged = ATOMIC_FLAG_INIT;
    if (kind == CODBOD_CHEAT_GRENADES)
        codbod_cheat_trace_once(options, "infinite-frag", player, &frag_logged);
    else
        codbod_cheat_trace_once(options, "infinite-tactical", player, &tactical_logged);
}

/* 0x8109fce2 has the owner saved by the entry prologue and the inventory in r5. */
void recomp_ihook_codbod_cheat_infinite_equipment(Cpu *c, int reg) {
    const int options = codbod_gameplay_cheats();
    if (reg != 0 || (!(options & (CODBOD_CHEAT_GRENADES | CODBOD_CHEAT_TACTICAL)) && !codbod_rumble_listening())) return;
    codbod_equipment_debit(c, options, RD32(c->r[13] + 0x7cu), c->r[8], c->r[5]);
}

/* 0x810a09e2 uses the same lookup on the actor kept in r5. */
void recomp_ihook_codbod_cheat_infinite_equipment_alt(Cpu *c, int reg) {
    const int options = codbod_gameplay_cheats();
    if (reg != 0 || (!(options & (CODBOD_CHEAT_GRENADES | CODBOD_CHEAT_TACTICAL)) && !codbod_rumble_listening())) return;
    codbod_equipment_debit(c, options, c->r[5], c->r[7], 0u);
}

#endif
