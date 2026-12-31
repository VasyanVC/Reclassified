#ifndef CODBOD_WORLD_FOV_H
#define CODBOD_WORLD_FOV_H

#include <math.h>
#include "../../runtime/ui/codbod_fov_limits.h"

static const float codbod_half_angle_radians = 0.008726646259971648f;

static inline float codbod_fov_target(double requested) {
    return requested < CODBOD_FOV_MIN ? CODBOD_FOV_MIN :
           requested > CODBOD_FOV_MAX ? CODBOD_FOV_MAX : (float)requested;
}

static inline float codbod_fov_scale(float target) {
    return tanf(target * codbod_half_angle_radians) / tanf(CODBOD_FOV_DEFAULT * codbod_half_angle_radians);
}

static inline float codbod_scale_lens(float angle, float scale) {
    return atanf(scale * tanf(angle * codbod_half_angle_radians)) / codbod_half_angle_radians;
}

static inline float codbod_world_fov(float authored, double requested) {
    const float hip = CODBOD_FOV_DEFAULT;
    if (!isfinite(authored) || authored < 0.5f || authored > hip + 0.001f ||
        !isfinite(requested) || requested == hip) return authored;

    const float target = codbod_fov_target(requested);
    if (target == hip) return authored;
    if (authored >= hip) return target;

    /* Scale the complete authored lens curve by one perspective ratio. This
     * preserves each sight's relative zoom and the engine's ADS timing. */
    return codbod_scale_lens(authored, codbod_fov_scale(target));
}

typedef struct {
    float angle, right, up;
} CodBodViewmodelAdjustment;

static inline float codbod_viewmodel_zoom_span(float world, float aim_target, float weapon,
                                               float aimed_weapon, float previous_span) {
    const float default_span = 14.0f;
    const float hip = CODBOD_FOV_DEFAULT;
    if (!isfinite(world) || !isfinite(aim_target) || aim_target < 0.5f || aim_target > hip + 0.001f)
        return 0.0f;
    const float depth = hip - aim_target;
    const float current = hip - world;
    if (depth < 0.02f && current <= 0.001f) return 0.0f;
    /* A shallow sight uses the unchanged 80-degree weapon lens. Deep sights
     * can target 67 degrees briefly on release, so keep their normal fade
     * until both world lenses have returned to hip. */
    if (previous_span == default_span || weapon != 80.0f || aimed_weapon != 80.0f ||
        current > 1.0f || depth > 1.0f)
        return default_span;
    return depth >= 0.02f ? depth : previous_span;
}

static inline CodBodViewmodelAdjustment codbod_viewmodel_adjustment(float world, float weapon,
                                                                     double requested, float zoom_span) {
    CodBodViewmodelAdjustment result = {weapon, 0.0f, 0.0f};
    const float hip = CODBOD_FOV_DEFAULT;
    if (!isfinite(world) || world < 0.5f || world > hip + 0.001f ||
        !isfinite(weapon) || weapon < 0.5f || weapon > 122.0f || !isfinite(requested)) return result;

    const float target = codbod_fov_target(requested);
    if (target == hip) return result;

    /* Pistols may use the same weapon lens and only a fraction of a degree
     * of world zoom. Fade the hip offset over the actual authored range. */
    const float world_hip = 1.0f - (hip - world) / (zoom_span > 0.0f ? zoom_span : 14.0f);
    const float weapon_hip = (weapon - 55.0f) / 25.0f;
    const float progress = fminf(1.0f, fmaxf(0.0f, fminf(world_hip, weapon_hip)));
    if (progress <= 0.0f) return result;
    const float fraction = progress * progress * (3.0f - 2.0f * progress);
    const float scale = 1.0f + (powf(codbod_fov_scale(target), 0.30f) - 1.0f) * fraction;
    result.angle = fminf(122.0f, codbod_scale_lens(weapon, scale));

    const float range = target > hip ? CODBOD_FOV_MAX - hip : hip - CODBOD_FOV_MIN;
    const float travel = (target - hip) / range * fraction;
    result.right = -0.014f * travel;
    result.up = 0.022f * travel;
    return result;
}

#endif
