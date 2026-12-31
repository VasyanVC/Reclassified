/* Decode only the verified packed world projection. Observe matrices already
 * loaded into the draw's vertex constants. No camera or game state is edited. */
#pragma once
#include <stdint.h>
#include <math.h>

typedef struct {
    uint64_t frame;
    const void *color, *motion, *depth;
    unsigned tested;
    struct {
        unsigned n;
        int reversed;
        float fy2;
    } group[3];
} CodFsrCameraVotes;

typedef struct {
    float znear, zfar, vertical;
    int inverted;
} CodFsrProjection;

static inline void cod_fsr_camera_begin(CodFsrCameraVotes *v, uint64_t frame,
        const void *color, const void *motion, const void *depth) {
    *v = (CodFsrCameraVotes){.frame=frame, .color=color, .motion=motion, .depth=depth};
}

static inline float cod_fsr_dot(const float *a, const float *b) {
    return a[0]*b[0]+a[4]*b[4]+a[8]*b[8];
}

/* Rows of a rigid world-view-projection transform. Translation and model
 * scale do not belong in the lens. Verify the Z column against the known
 * finite symmetric clip projection BEFORE the viewport remap z=(z/w+1)/2.
 * Recovering far directly from rounded fp32 z would be ill-conditioned. */
static inline void cod_fsr_camera_sample(CodFsrCameraVotes *v, const float m[16],
        int reversed, float zoff, float zscale) {
    if (v->tested >= 128 || zoff != 0.5f || zscale != 0.5f) return;
    v->tested++;
    if (!(isfinite(m[12]) && isfinite(m[13]))) return;
    const float x=cod_fsr_dot(m,m), y=cod_fsr_dot(m+1,m+1), w=cod_fsr_dot(m+3,m+3);
    if (!(w>1.e-6f && w<1.e6f && x>0.15f*w && x<10000.f*w &&
          /* Archived Vita projections and the live PC world lens (3.1538)
           have distinct squared aspect ratios. Keep the gap rejected. */
          ((y>3.095f*x && y<3.13f*x) || (y>3.152f*x && y<3.156f*x)))) return;
    const float xy=cod_fsr_dot(m,m+1), xw=cod_fsr_dot(m,m+3), yw=cod_fsr_dot(m+1,m+3);
    if (!(xy*xy<1.e-6f*x*y && xw*xw<1.e-6f*x*w && yw*yw<1.e-6f*y*w)) return;
    const float a=reversed ? -1.00002002f : 1.00002002f;
    const float dz0=m[2]-a*m[3], dz1=m[6]-a*m[7], dz2=m[10]-a*m[11];
    if (!(dz0*dz0+dz1*dz1+dz2*dz2 < 1.e-11f*w)) return;
    const float b=(reversed?1.f:-1.f)*(m[14]-a*m[15]);
    const float b2=b*b;
    if (!(b>0.f && ((b2>0.000396f && b2<0.000404f) ||
                     (b2>0.000396f*w && b2<0.000404f*w)))) return;
    const float fy2=y/w;
    for (unsigned k=0;k<3;k++) {
        if (!v->group[k].n) {
            v->group[k].fy2=fy2;
            v->group[k].reversed=reversed;
        }
        if (v->group[k].reversed==reversed && fabsf(v->group[k].fy2-fy2)<fy2*0.0005f) {
            v->group[k].n++;
            return;
        }
    }
}

/* The preceding frame predicts the main scene. Never bind its old depth to
 * new color and motion textures merely because all three have the same size. */
static inline int cod_fsr_camera_matches(const CodFsrCameraVotes *v, uint64_t frame,
        const void *color, const void *motion, const void *depth) {
    return frame && frame==v->frame && color && color==v->color && motion && motion==v->motion &&
        depth && depth==v->depth;
}

/* One world lens must dominate the eligible draws in THIS frame. A distinct
 * first-person projection, a tie or stale texture handles cannot win by
 * being the last draw. Only the SDK inputs are affected. */
static inline CodFsrProjection cod_fsr_camera_resolve(const CodFsrCameraVotes *v, uint64_t frame,
        const void *color, const void *motion, const void *depth, int fallback) {
    if (cod_fsr_camera_matches(v,frame,color,motion,depth)) {
        for (unsigned k=0;k<3;k++) {
            if (v->group[k].n>=16 && v->group[k].n*3>=2*v->tested)
                return (CodFsrProjection){.znear=0.01f,.zfar=999.f,
                    .vertical=2.f*atanf(1.f/sqrtf(v->group[k].fy2)),
                    .inverted=v->group[k].reversed};
        }
    }
    return (CodFsrProjection){.inverted=fallback};
}
