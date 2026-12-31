#include "codbod_gxp_version.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gfx.h"
#include "hle.h"
#include "padbind.h"
#include "cascade_bindings.h"
#include "codbod_square_glyph.h"
#include "platform.h"
#include "prompt_icon.h"
#include <math.h>
#include "codbod_inline_icon.h"
#include "codbod_qol_hud.h"
extern int (*gfx_inline_prompts)(const GfxDraw *, void (*)(const GfxDraw *));
#include "settings.h"

/* FNV-1a over the level-zero Vita BC3 blocks from the named menu assets.
 * Their texture descriptor ends at 0x3fc. The 80-byte footer is outside
 * the payload. The Operations draw confirms these exact bytes at runtime. */
static const struct {
    uint64_t hash;
    unsigned width;
    int action;
} menu_prompts[] = {
    {0x26d3476706b8973aull, 32, PBA_CROSS},
    {0x232e3bb826740b1dull, 32, PBA_CIRCLE},
    {0x5a1affdc69cb332dull, 32, PBA_SQUARE},
    {0x3c2d5d247f9058a5ull, 32, PBA_TRIANGLE},
    {0xaf702884f8fa843dull, 64, PBA_L},
    {0x0241ac9c9f2be59cull, 64, PBA_R},
    {0x6ec3455964d4d2ecull, 32, PBA_UP},
    {0x23cc178a46041beeull, 32, PBA_DOWN},
    {0xa51ccd862f4e5582ull, 32, PBA_LEFT},
    {0xcd19849806b413bbull, 32, PBA_RIGHT},
};

static struct { uint32_t address; PromptIcon icon; } menu_images[PBA_N];

extern void (*gfx_prompt_replace)(GfxDraw *);
extern PromptIcon (*gfx_prompt_square)(int reload);
extern void (*gfx_prompt_font_pixels)(const GfxTexture *, PromptIcon, uint8_t *);
PromptIcon window_codbod_menu_icon(int action);

static uint64_t prompt_hash(const uint8_t *data, size_t count) {
    uint64_t hash = 14695981039346656037ull;
    for (size_t i = 0; i < count; ++i) hash = (hash ^ data[i]) * 1099511628211ull;
    return hash;
}

int codbod_menu_prompt_action(const GfxTexture *t) {
    if (!t->data || t->height != 32 || (t->width != 32 && t->width != 64) ||
        t->format >> 24 != 0x87 || ((t->u_mode >> 4) & 3) != 1) return -1;

    const uint64_t hash = prompt_hash(G(t->data), (size_t)t->width * t->height);
    for (unsigned i = 0; i < sizeof menu_prompts / sizeof menu_prompts[0]; ++i)
        if (menu_prompts[i].width == t->width && menu_prompts[i].hash == hash)
            return menu_prompts[i].action;
    return -1;
}

static void replace_menu_prompt(GfxTexture *t, int action, PromptIcon icon) {
    if (icon.style == PROMPT_ORIGINAL) return;
    const uint32_t bytes = 4u * t->width * t->height;
    uint32_t address = menu_images[action].address;
    if (!address) {
        address = guest_alloc(bytes, 64);
        if (!address || !plat_commit_range(G(address), bytes)) return;
        menu_images[action].address = address;
    }
    if (memcmp(&menu_images[action].icon, &icon, sizeof icon)) {
        gfx_guest_writing(address, bytes);
        memset(G(address), 0, bytes);
        prompt_icon_draw(icon, G(address), t->width, t->height);
        gfx_guest_written(address, bytes);
        menu_images[action].icon = icon;
        const char *trace = getenv("RECOMP_CODBOD_PROMPT_TRACE");
        if (trace && !strcmp(trace, "1"))
            fprintf(stderr, "    CoD prompt texture: action %d style %u label %s\n", action, icon.style, icon.label);
    }
    t->data = address;
    t->format = 0x0c000000u | (t->format & 0x00030000u); /* Linear RGBA8. */
    t->u_mode &= 15;
    t->v_mode &= 15;
}

static void replace_prompt_textures(GfxDraw *draw) {
    for (unsigned i = 0; i < sizeof draw->tex / sizeof draw->tex[0]; ++i) {
        GfxTexture *t = &draw->tex[i];
        const int action = codbod_menu_prompt_action(t);
        if (action >= 0)
            replace_menu_prompt(t, action, window_codbod_menu_icon(action));
    }
}

static PromptIcon square_icon(int reload) {
    return window_codbod_bound_icon(reload ? PBA_SQUARE : CAS_INTERACT);
}

static void replace_pickup_pixels(const GfxTexture *t, PromptIcon icon, uint8_t *rgba) {
    const unsigned stride = 1024;
    const uint8_t *src = G(t->data);
    unsigned patched = 0;
    for (unsigned g = 0; g < sizeof codbod_square_glyphs / sizeof codbod_square_glyphs[0]; g++) {
        const CodBodSquareGlyph *glyph = &codbod_square_glyphs[g];
        const unsigned n = glyph->size, j = glyph->offset;
        const unsigned size = n + 2;
        const unsigned art_size = size + 4;
        uint8_t key[35 * 35 * 4];
        for (unsigned y = 1; y + n < stride; y++) {
            const uint8_t *row = src + y * stride;
            const uint8_t *next = row + 1 + j;
            const uint8_t *end = row + stride - n + j;
            while (next < end) {
                const uint8_t *hit = memchr(next, glyph->prefix[0], (size_t)(end - next));
                if (!hit) break;
                next = hit + 1;
                const unsigned x = (unsigned)(hit - row) - j - 1;
                if (!codbod_square_glyph_at(src + (y - 1) * stride + x, glyph)) continue;

                memset(key, 0, sizeof key);
                prompt_icon_draw(icon, key, art_size, art_size);
                /* The game's text shader takes coverage from alpha. Keep the
                 * original glyph cell, baseline and UVs for the filled cutout. */
                for (unsigned r = 0; r < size; r++) {
                    uint8_t *out = rgba + 4 * ((y - 1 + r) * stride + x);
                    const uint8_t *in = key + ((r + 2) * art_size + 2) * 4;
                    for (unsigned c = 0; c < size; c++, in += 4, out += 4)
                        out[3] = in[3];
                }
                patched++;
            }
        }
    }
    if (patched) {
        const char *trace = getenv("RECOMP_CODBOD_PROMPT_TRACE");
        if (trace && !strcmp(trace, "1"))
            fprintf(stderr, "    CoD pickup glyph: %u atlas cells, style %u label %s\n", patched, icon.style, icon.label);
    }
}

/* Scaleform layouts own line breaks, alignment and transformations.
 * A reserved RGB tag marks a single glyph in a mixed text batch. Replace
 * its six indices only, keeping the native position and any batch index. */
typedef struct { float x,y; uint32_t color; float u,v; } InlineVertex;
enum { INLINE_W=128, INLINE_H=64, INLINE_AREA=INLINE_W*INLINE_H };
static struct { uint32_t data; PromptIcon icon; } inline_images[TEXT_ACTIONS];

static uint32_t inline_texture(int action, PromptIcon icon) {
    uint32_t addr=inline_images[action].data;
    if (!addr) {
        addr=guest_alloc(2*INLINE_AREA,64);
        if (!addr || !plat_commit_range(G(addr),2*INLINE_AREA)) return 0;
        inline_images[action].data=addr;
    }
    if (memcmp(&inline_images[action].icon,&icon,sizeof icon)) {
        uint8_t rgba[4*INLINE_AREA]={0};
        prompt_icon_draw_hud(icon,rgba,INLINE_W,INLINE_H);
        gfx_guest_writing(addr,2*INLINE_AREA);
        uint8_t *masks=G(addr);
        for (unsigned i=0;i<INLINE_AREA;i++) {
            const unsigned alpha=rgba[i*4+3], red=rgba[i*4];
            masks[i]=alpha;
            masks[INLINE_AREA+i]=alpha && red<184 ? (184-red)*alpha/160 : 0;
        }
        gfx_guest_written(addr,2*INLINE_AREA);
        inline_images[action].icon=icon;
    }
    return addr;
}

static void inline_slice(const GfxDraw *d,unsigned first,unsigned count,void (*emit)(const GfxDraw *)) {
    if (!count) return;
    GfxDraw part=*d;
    part.indices+=first*(d->index_format?4:2);
    part.count=count;
    emit(&part);
}

static int inline_prompts(const GfxDraw *d,void (*emit)(const GfxDraw *)) {
    if ((d->vprog!=CODBOD_GXP(0x8196cd40u, 0x8195da70u) && d->vprog!=CODBOD_GXP(0x8196d080u, 0x8195ddb0u)) ||
        !d->indices || d->count%6 || d->tex[0].format!=0x7000 || !d->stream[0] ||
        d->nattr<3 || d->nattr>4 || d->stride[0]<sizeof(InlineVertex) || d->stride[0]>32 ||
        d->attr[0].format!=9 || d->attr[1].format!=4 || d->attr[2].format!=9 ||
        d->attr[0].offset || d->attr[1].offset!=8 || d->attr[2].offset!=12 ||
        d->attr[0].stream || d->attr[1].stream || d->attr[2].stream) return 0;
    const unsigned stride=d->stride[0];
    if (d->nattr==4 && (d->attr[3].stream || d->attr[3].offset>=stride)) return 0;
    unsigned first=0;
    static uint32_t scratch;
    const unsigned step=d->index_format?4:2;
    for (unsigned j=0;j<d->count;j+=6) {
        unsigned ix=d->index_format?RD32(d->indices+step*j):RD16(d->indices+step*j);
        unsigned color=RD32(d->stream[0]+ix*stride+8);
        if ((color&0xffff)!=0x02ac) continue;
        unsigned action=((color>>16)&255)-0x40u;
        if (action>=TEXT_ACTIONS) continue;
        InlineVertex quad[6];
        uint8_t vertices[6*32];
        float x0=INFINITY,y0=INFINITY,x1=-INFINITY,y1=-INFINITY;
        int valid=1;
        for (unsigned i=0;i<6;i++) {
            unsigned index=d->index_format?RD32(d->indices+step*(j+i)):RD16(d->indices+step*(j+i));
            /* Preserve the transform selector in packed Scaleform batches. */
            memcpy(vertices+i*stride,G(d->stream[0]+index*stride),stride);
            memcpy(&quad[i],vertices+i*stride,sizeof(InlineVertex));
            if (quad[i].color!=color) valid=0;
            x0=fminf(x0,quad[i].x); x1=fmaxf(x1,quad[i].x);
            y0=fminf(y0,quad[i].y); y1=fmaxf(y1,quad[i].y);
        }
        if (!valid || !(x1>x0 && y1>y0)) continue;
        if (!scratch) {
            uint32_t addr=guest_alloc(512,64);
            if (!addr || !plat_commit_range(G(addr),512)) continue;
            scratch=addr;
            for (unsigned i=0;i<6;i++) WR16(scratch+i*2,i);
        }
        PromptIcon icon=codbod_inline_icon(action);
        uint32_t masks=inline_texture(action,icon);
        if (!masks) continue;
        inline_slice(d,first,j-first,emit);
        first=j+6;
        GfxDraw part=*d;
        part.count=6; part.indices=scratch; part.index_format=0;
        part.tex[0].width=INLINE_W; part.tex[0].height=INLINE_H;
        float h=(y1-y0)*1.12f;
        for (unsigned i=0;i<6;i++) {
            InlineVertex *p=&quad[i];
            p->u=(p->x-x0)/(x1-x0); p->v=(p->y-y0)/(y1-y0);
            p->x=(x0+x1)*.5f+(p->u-.5f)*2*h;
            p->y=(y0+y1)*.5f+(p->v-.5f)*h;
        }
        for (unsigned layer=0;layer<2;layer++) {
            part.tex[0].data=masks+layer*INLINE_AREA;
            part.stream[0]=scratch+64+layer*192;
            for (unsigned i=0;i<6;i++) {
                quad[i].color=(color&0xff000000u)|(layer?0x282118:0xdacdb8);
                memcpy(vertices+i*stride,&quad[i],sizeof(InlineVertex));
            }
            gfx_guest_writing(part.stream[0],6*stride);
            memcpy(G(part.stream[0]),vertices,6*stride);
            gfx_guest_written(part.stream[0],6*stride);
            emit(&part);
        }
        if (action == CAS_BREATH && (color >> 24)) gfx_codbod_inline_breath();
    }
    if (!first) return 0;
    inline_slice(d,first,d->count-first,emit);
    return 1;
}

void codbod_prompt_textures_init(void) {
    prompt_icon_configure(settings_int("codbod_prompt_size",85), settings_int("codbod_prompt_alpha",95));
    const char *title = getenv("RECOMP_TITLE"), *enable = getenv("RECOMP_CODBOD_PROMPTS");
    if (title && !strcmp(title, "PCSB00232") && (!enable || !strcmp(enable, "1"))) {
        gfx_prompt_replace = replace_prompt_textures;
        gfx_inline_prompts = inline_prompts;
        gfx_prompt_font_pixels = replace_pickup_pixels;
        gfx_prompt_square = square_icon;
    }
}
