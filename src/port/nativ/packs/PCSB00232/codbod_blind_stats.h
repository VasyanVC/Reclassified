#include "codbod_region.h"
#ifndef CODBOD_BLIND_STATS_H
#define CODBOD_BLIND_STATS_H

/* Offline actor listener at 0x81055090, after the recipient and AI checks,
 * immediately before dispatching reaction 8. The player visual effect follows
 * another path. The constructors at 0x8109d584 / 0x8109db12 select the event.
 *
 * The actor's synchronous dispatch at 0x8109d9e4 puts its packet at SP+0x40
 * and the resolved owner ID at SP+0x90 (lookup 0x8109d714). Require that
 * dispatcher's saved return address before using the enclosing frame. */
void recomp_ihook_codbod_ai_stun(Cpu *c, int reg) {
    if (reg != 2 || c->r[1] != 8u) return;
    const uint32_t event = c->r[6], target = c->r[4];
    if (!target || !event || (event & 3u) || event <= c->r[13] ||
        event - c->r[13] > 0x10000u || event - c->r[13] < 0x44u ||
        RD32(event) != CODBOD_RO(0x818e27f4u)) return;
    const uint32_t type = RD32(event + 4u);
    if (type != 0x129u && type != 0x128u) return;
    const uint32_t player = codbod_cheat_local_player();
    const uint32_t caller = RD32(event - 0x44u);
    const uint32_t owner = caller == 0x8109d9e9u ? RD32(event + 0x50u) : 0;
    const int credited = owner && player && owner == RD32(player + 0x340u) &&
        codbod_cheat_is_hostile(player, target) && RD32(target + 0x340u) == RD32(event + 8u);
    if (getenv("RECOMP_CODBOD_TACTICAL_AUDIT"))
        fprintf(stderr, "CoD-BOD tactical: type=%#x caller=%#x owner=%#x target=%#x credited=%d\n",
                type, caller, owner, RD32(event + 8u), credited);
    if (credited) codbod_combat_event(type == 0x129u ? 'i' : 'c', 1);
}

#endif
