#ifndef CODBOD_CANVAS_H
#define CODBOD_CANVAS_H

/* The Scaleform canvas and Vita touch panel share the same centered safe area.
 * The 3D view uses all of the window. */
static inline void codbod_canvas_scale(float ratio, float *x, float *y) {
    *x = ratio > 1.0f ? 1.0f / ratio : 1.0f;
    *y = ratio > 0.0f && ratio < 1.0f ? ratio : 1.0f;
}
#endif
