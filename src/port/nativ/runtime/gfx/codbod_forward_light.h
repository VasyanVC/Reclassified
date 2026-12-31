#ifndef CODBOD_FORWARD_LIGHT_H
#define CODBOD_FORWARD_LIGHT_H

#include <stdint.h>

static inline int codbod_forward_cascade_limit_valid(uint16_t limit) {
    /* m_LightInfo.w is the maximum index into the four cascade matrices. */
    return limit == 0x0000u || limit == 0x3c00u || limit == 0x4000u || limit == 0x4200u;
}

#endif
