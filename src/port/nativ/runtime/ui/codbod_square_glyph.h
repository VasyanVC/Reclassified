#ifndef CODBOD_SQUARE_GLYPH_H
#define CODBOD_SQUARE_GLYPH_H

#include <stdint.h>
#include <string.h>

/* Original Scaleform Square glyph cells. The transparent border is part of
 * each fingerprint, so an unrelated outlined letter cannot match. */
typedef struct {
    unsigned size, offset;
    uint8_t prefix[8];
    uint64_t hash;
} CodBodSquareGlyph;

static const CodBodSquareGlyph codbod_square_glyphs[] = {
    {29, 10, {0x20,0x62,0x83,0xa0,0xa6,0x9f,0x8d,0x68}, 0xdf6e748bfbaf3933ull},
    {26,  9, {0x47,0x7e,0x9d,0xb0,0xab,0x8a,0x65,0x3d}, 0xcf16a79f22c2197cull},
    {21,  5, {0x0e,0x66,0xab,0xde,0xf7,0xff,0xf6,0xdd}, 0x845b52f374cbcc14ull},
};

static inline int codbod_square_glyph_at(const uint8_t *cell, const CodBodSquareGlyph *glyph) {
    if (memcmp(cell + 1024 + glyph->offset + 1, glyph->prefix, sizeof glyph->prefix)) return 0;
    const unsigned size = glyph->size + 2;
    uint64_t hash = 14695981039346656037ull;
    for (unsigned y = 0; y < size; ++y)
        for (unsigned x = 0; x < size; ++x) hash = (hash ^ cell[y * 1024 + x]) * 1099511628211ull;
    return hash == glyph->hash;
}

#endif
