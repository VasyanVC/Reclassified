#include "codbod_region.h"
#ifndef CODBOD_PLAYER_HUD_H
#define CODBOD_PLAYER_HUD_H
#include "codbod_movement_stats.h"

/* The authenticated game module has a 32-byte current-level name at this
 * address. Accept only the exact Operations names, without a mode suffix. */
static unsigned codbod_current_operation(void) {
    const uint32_t level = 0x820998fcu;
    if (RD32(level) != 0x7373694du || RD32(level + 4u) != 0x5f6e6f69u || RD8(level + 10u) != 0)
        return 0;
    const unsigned tens = RD8(level + 8u) - '0', ones = RD8(level + 9u) - '0';
    return tens <= 1u && ones <= 9u ? 10u * tens + ones : 0;
}

/* In 1.02 the stance machine drives the camera and animations. It can commit
 * prone while the collision code still uses the crouch shape as a fallback. */
extern void window_codbod_posture(unsigned state);
static CodbodMotion codbod_motion;
static void codbod_report_player_qol(void) {
    unsigned movement = 255;
    int posture = 0;
    const uint32_t slot = RD32(0x8207c270u);
    if ((RD32(0x820c2b80u) & 0xffu) == 0 && slot < 8u) {
        const uint32_t player = RD32(0x8207bde8u + slot * 0x90u);
        if (player >= 0x10000000u && player < 0x80000000u && !(player & 3u) &&
            RD32(player) == CODBOD_RO(0x818de8b0u) && (RD32(player + 0x33cu) & 1u) &&
            RD32(player + 0x340u) != 0u) {
            const uint32_t control = RD32(player + 0x56cu);
            if (control >= 0x10000000u && control < 0x80000000u && !(control & 3u) &&
                RD32(control) == CODBOD_RO(0x818df0d0u) && RD32(control + 0x1cu) == player) {
                /* The accepted animation transition and its destination share
                 * a HUD pose, so settling cannot retrigger the notification. */
                movement = RD32(control + 0x1b98u);
                extern unsigned display_codbod_motion_input(void);
                const uint32_t idx=RD32(control+12);
                const uint32_t act=idx<2 ? RD32(control+4+idx*4):0;
                const unsigned action=codbod_cheat_heap_pointer(act)?RD32(act+12):0;
                const unsigned input=display_codbod_motion_input();
                codbod_sample_motion(&codbod_motion,player,RD32(player+0x340u),display_frames(),
                    display_frame_rate_60()?60:30,rdf(player+0x318u),rdf(player+0x31cu),
                    rdf(player+0x320u),action,input&1u,input&0x4000u);
                switch (movement) {
                case 0: case 5: posture = 1; break;
                case 1: case 4: case 7: posture = 2; break;
                case 2: case 6: posture = 3; break;
                default: break;
                }
            }
        }
    }
    if (movement==255) codbod_motion.actor=0;
    window_codbod_posture(movement);
    gfx_codbod_qol_state(posture, codbod_current_operation());
}

#endif
