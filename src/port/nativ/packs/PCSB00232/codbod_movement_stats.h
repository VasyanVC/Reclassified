#ifndef CODBOD_MOVEMENT_STATS_H
#define CODBOD_MOVEMENT_STATS_H

#include <stdint.h>
#include <math.h>

/* One camera update may be delivered twice per displayed frame. Integrate
 * positions, never the number of updates or the requested stick speed. */
typedef struct {
    uint32_t actor, id;
    uint64_t frame, jump_until;
    float x,y,z,jump_z;
    double remainder[2];
    int sprint, rising, jump_down;
    float step_x, step_y, sprint_x, sprint_y;
    uint64_t airborne_until;
} CodbodMotion;

/* The walk animation can keep sending footfalls against a wall. Require
 * displacement since the previous footfall, even for the local actor. */
static int codbod_accept_step(CodbodMotion *m, uint32_t actor, uint64_t frame) {
    if (!actor || actor!=m->actor || frame<m->airborne_until || frame-m->frame>4) return 0;
    const float dx=m->x-m->step_x, dy=m->y-m->step_y;
    if (dx*dx+dy*dy<0.01f) return 0;
    m->step_x=m->x; m->step_y=m->y;
    return 1;
}

static void codbod_sample_motion(CodbodMotion *m, uint32_t actor, uint32_t id,
        uint64_t frame, unsigned hz, float x, float y, float z, unsigned action,
        int moving, int jump_down) {
    if (!actor || !isfinite(x) || !isfinite(y) || !isfinite(z)) {
        m->actor=0;
        return;
    }
    const float dx=x-m->x, dy=y-m->y, dz=z-m->z;
    const float metres=sqrtf(dx*dx+dy*dy);
    const int sprint=action==50; /* cFPSDashState */
    if (m->actor!=actor || m->id!=id || frame<m->frame || frame-m->frame>4 ||
        metres>1.0f || fabsf(dz)>1.0f) {
        /* Spawn, teleport, loading screen or a new local actor. */
        m->jump_until=m->airborne_until=0;
        m->step_x=m->sprint_x=x; m->step_y=m->sprint_y=y;
        m->rising=0;
        m->sprint=sprint;
    } else {
        if (!sprint) {
            m->sprint_x=x; m->sprint_y=y;
        } else if (moving && !m->sprint && hypotf(x-m->sprint_x,y-m->sprint_y)>=0.18f) {
            codbod_combat_event('3',1);
            m->sprint=1;
        }
        if (moving && metres>0.0005f) {
            double *rest=&m->remainder[sprint];
            *rest+=metres;
            if (*rest>=1.0) {
                codbod_combat_event(sprint?'2':'1',1);
                *rest-=1.0;
            }
        }
        /* The first-person controller keeps cFPSWalkState in mid-air.
         * Require a new mapped jump press AND sustained upward travel. */
        if (jump_down && !m->jump_down && frame>=m->airborne_until) {
            m->jump_z=m->z;
            m->jump_until=frame+hz/3;
            m->rising=0;
        }
        if (m->jump_until && frame<=m->jump_until && dz>0.015f) {
            if (++m->rising>=2 && z-m->jump_z>0.30f) {
                codbod_combat_event('4',1);
                m->airborne_until=frame+hz/2;
                m->jump_until=0;
            }
        }
    }
    m->actor=actor; m->id=id; m->frame=frame;
    m->x=x; m->y=y; m->z=z;
    if (!sprint) m->sprint=0;
    m->jump_down=jump_down;
}
#endif
