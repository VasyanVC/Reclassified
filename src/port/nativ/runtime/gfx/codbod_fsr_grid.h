/* PCSB00232: one coordinate transform for all deferred surfaces.
 * Public IDs 0..3 are stored in older profiles. Balanced was added as 4.
 * The 720x408 viewport lives inside a 1024-column guest allocation. Never
 * scale a byte address or use the pitch as the visible FSR input width. */
#pragma once
#include <stdint.h>
enum { COD_FSR_OFF, COD_FSR_NATIVE, COD_FSR_QUALITY, COD_FSR_PERFORMANCE, COD_FSR_BALANCED };
enum { COD_X = 720, COD_Y = 408 };

static inline unsigned cod_fsr_divisor(unsigned mode) {
    return mode == COD_FSR_QUALITY ? 15 : mode == COD_FSR_BALANCED ? 17 :
           mode == COD_FSR_PERFORMANCE ? 20 : 10;
}
/* Integer routes retain the old scale keys. A tagged axis stores the
 * nominal output size and the divisor, not a rounded-up surface allocation.
 * E.g. 2x Performance can still reuse all exact 1x paths. */
static inline uint8_t cod_fsr_axis(unsigned out, unsigned mode) {
    unsigned d=cod_fsr_divisor(mode);
    if ((10*out)%d==0) return (uint8_t)(10*out/d);
    return (uint8_t)(0x80u | (mode<<4) | out);
}
static inline int cod_fract(unsigned code) { return (code & 0x80u)!=0; }
static inline unsigned cod_visible(unsigned code,unsigned base) {
    if (!cod_fract(code)) return base*code;
    unsigned d=cod_fsr_divisor((code>>4)&7);
    return 2u*((5u*base*(code&15u)+d/2u)/d);
}
static inline float cod_ratio(unsigned code,unsigned base) {
    return cod_fract(code) ? (float)cod_visible(code,base)/(float)base : (float)code;
}
static inline unsigned cod_edge(unsigned code,unsigned pos,unsigned base) {
    if (!cod_fract(code)) return code*pos;
    /* A tie belongs to the guest pixel on the right, matching floor()
     * at physical texel centres in cod_guest. */
    return (pos*cod_visible(code,base)+(base-1u)/2u)/base;
}
static inline unsigned cod_guest(unsigned code,unsigned pos,unsigned base) {
    if (!cod_fract(code)) return pos/code;
    return ((2u*pos+1u)*base)/(2u*cod_visible(code,base));
}
/* Half-open boundaries, never independently rounded origin and length. */
static inline int cod_span(unsigned code,unsigned start,unsigned end,unsigned base) {
    return (int)cod_edge(code,end,base)-(int)cod_edge(code,start,base);
}
static inline unsigned cod_width_multiple(unsigned grid,unsigned scale_x,unsigned scale_y) {
    unsigned x=(scale_x*grid+scale_y/2u)/scale_y;
    return x>8?8:x;
}
static inline int cod_fsr_phases(unsigned output,unsigned input) {
    float k=(float)output/(float)input;
    return (int)(8.0f*k*k);
}
