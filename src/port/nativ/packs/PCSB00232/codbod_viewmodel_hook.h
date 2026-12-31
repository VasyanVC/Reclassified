#ifndef CODBOD_VIEWMODEL_HOOK_H
#define CODBOD_VIEWMODEL_HOOK_H

#include "codbod_fov.h"

/* Runs after the weapon layer's authored interpolation is cached and before
 * the native perspective setter consumes this frame's gun camera and lens. */
void recomp_ihook_codbod_viewmodel_fov(Cpu *c, int reg) {
    (void)reg;
    const uint32_t rig = 0x8205c8d0u;
    const uint32_t camera = c->r[0];
    if (!camera || camera != c->r[4] || c->r[1] != 0x81932a28u ||
        c->vfp.s[0] != RD32(0x81932a28u) || camera == RD32(0x81932f30u) ||
        camera == RD32(0x81932f34u) || (RD32(rig) & 4u) || RD32(camera + 0x118u) != 0u ||
        rdf(camera + 0x100u) != 720.0f || rdf(camera + 0x104u) != 408.0f) return;

    const uint32_t slot = RD32(rig + 0x398u), player_camera = 0x8205aac0u;
    if (slot >= 16u || RD32(rig + 0x3a8u + slot * 0x280u) != player_camera) return;

#ifdef CODBOD_MARK_WEAPON_CAMERA
    CODBOD_MARK_WEAPON_CAMERA(camera);
#endif
    const double requested = settings_float(CODBOD_FOV_KEY, CODBOD_FOV_DEFAULT);
    const float world = rdf(rig + 0x340u);
    /* +0x80 is the world target and s18 is the aimed weapon-lens endpoint.
     * The rig and s0 hold their respective interpolated lenses. */
    static float zoom_span;
    zoom_span = codbod_viewmodel_zoom_span(world, rdf(player_camera + 0x80u), c->vfp.f[0], c->vfp.f[18], zoom_span);
    const CodBodViewmodelAdjustment offset = codbod_viewmodel_adjustment(world, c->vfp.f[0], requested, zoom_span);
#ifdef CODBOD_TRACE_VIEWMODEL
    CODBOD_TRACE_VIEWMODEL(c->vfp.f[0], offset.angle);
#endif
    if (offset.right == 0.0f && offset.up == 0.0f) return;

    /* Move the layer camera in its own right/up basis and keep the inverse
     * view aligned. The native setter then rebuilds projection and culling. */
    const float inverse_right = rdf(camera + 0x70u) - offset.right;
    const float inverse_up = rdf(camera + 0x74u) - offset.up;
    float origin[3];
    for (unsigned i = 0; i < 3; ++i) {
        const uint32_t axis = camera + i * 4u;
        origin[i] = rdf(axis + 0x30u) + rdf(axis) * offset.right + rdf(axis + 0x20u) * offset.up;
        if (!isfinite(origin[i])) return;
    }
    if (!isfinite(inverse_right) || !isfinite(inverse_up)) return;

    for (unsigned i = 0; i < 3; ++i) wrf(camera + 0x30u + i * 4u, origin[i]);
    wrf(camera + 0x70u, inverse_right);
    wrf(camera + 0x74u, inverse_up);
    c->vfp.f[0] = offset.angle;
}

#endif
