#include "prompt_icon.h"
#include "fonts/keycap_ink.h"

#include <math.h>
#include <stddef.h>

/* Original 5x7 lettering. Each row holds five columns, left to right. */
static const uint8_t glyphs[95][7] = {
    ['!' - 32] = {4,4,4,4,4,0,4},
    ['"' - 32] = {10,10,10,0,0,0,0},
    ['#' - 32] = {10,10,31,10,31,10,10},
    ['$' - 32] = {4,15,20,14,5,30,4},
    ['%' - 32] = {24,25,2,4,8,19,3},
    ['&' - 32] = {12,18,20,8,21,18,13},
    ['\'' - 32] = {4,4,8,0,0,0,0},
    ['(' - 32] = {2,4,8,8,8,4,2},
    [')' - 32] = {8,4,2,2,2,4,8},
    ['*' - 32] = {0,4,21,14,21,4,0},
    ['+' - 32] = {0,4,4,31,4,4,0},
    [',' - 32] = {0,0,0,0,0,4,8},
    ['-' - 32] = {0,0,0,14,0,0,0},
    ['.' - 32] = {0,0,0,0,0,0,4},
    ['/' - 32] = {1,1,2,4,8,16,16},
    ['0' - 32] = {14,17,19,21,25,17,14},
    ['1' - 32] = {4,12,4,4,4,4,14},
    ['2' - 32] = {14,17,1,6,8,16,31},
    ['3' - 32] = {30,1,1,14,1,1,30},
    ['4' - 32] = {2,6,10,18,31,2,2},
    ['5' - 32] = {31,16,16,30,1,17,14},
    ['6' - 32] = {14,16,16,30,17,17,14},
    ['7' - 32] = {31,1,2,4,8,8,8},
    ['8' - 32] = {14,17,17,14,17,17,14},
    ['9' - 32] = {14,17,17,15,1,1,14},
    [':' - 32] = {0,0,4,0,0,4,0},
    [';' - 32] = {0,0,4,0,0,4,8},
    ['<' - 32] = {1,2,4,8,4,2,1},
    ['=' - 32] = {0,0,31,0,31,0,0},
    ['>' - 32] = {16,8,4,2,4,8,16},
    ['?' - 32] = {14,17,1,6,4,0,4},
    ['@' - 32] = {14,17,23,21,23,16,14},
    ['A' - 32] = {14,17,17,31,17,17,17},
    ['B' - 32] = {30,17,17,30,17,17,30},
    ['C' - 32] = {14,17,16,16,16,17,14},
    ['D' - 32] = {30,17,17,17,17,17,30},
    ['E' - 32] = {31,16,16,30,16,16,31},
    ['F' - 32] = {31,16,16,30,16,16,16},
    ['G' - 32] = {14,17,16,23,17,17,15},
    ['H' - 32] = {17,17,17,31,17,17,17},
    ['I' - 32] = {14,4,4,4,4,4,14},
    ['J' - 32] = {7,2,2,2,2,18,12},
    ['K' - 32] = {17,18,20,24,20,18,17},
    ['L' - 32] = {16,16,16,16,16,16,31},
    ['M' - 32] = {17,27,21,21,17,17,17},
    ['N' - 32] = {17,17,25,21,19,17,17},
    ['O' - 32] = {14,17,17,17,17,17,14},
    ['P' - 32] = {30,17,17,30,16,16,16},
    ['Q' - 32] = {14,17,17,17,21,18,13},
    ['R' - 32] = {30,17,17,30,20,18,17},
    ['S' - 32] = {15,16,16,14,1,1,30},
    ['T' - 32] = {31,4,4,4,4,4,4},
    ['U' - 32] = {17,17,17,17,17,17,14},
    ['V' - 32] = {17,17,17,17,17,10,4},
    ['W' - 32] = {17,17,17,21,21,27,17},
    ['X' - 32] = {17,17,10,4,10,17,17},
    ['Y' - 32] = {17,17,10,4,4,4,4},
    ['Z' - 32] = {31,1,2,4,8,16,31},
    ['[' - 32] = {14,8,8,8,8,8,14},
    ['\\' - 32] = {16,16,8,4,2,1,1},
    [']' - 32] = {14,2,2,2,2,2,14},
    ['^' - 32] = {4,10,17,0,0,0,0},
    ['_' - 32] = {0,0,0,0,0,0,31},
    ['`' - 32] = {8,4,0,0,0,0,0},
    ['{' - 32] = {6,4,4,8,4,4,6},
    ['|' - 32] = {4,4,4,4,4,4,4},
    ['}' - 32] = {12,4,4,2,4,4,12},
    ['~' - 32] = {0,0,9,22,0,0,0},
};

static int inside_round(float x, float y, float half_w, float half_h, float radius) {
    const float a = fmaxf(0, fabsf(x) - (half_w - radius));
    const float b = fmaxf(0, fabsf(y) - (half_h - radius));
    return a * a + b * b < radius * radius;
}

// Half-ellipse joined to straight strokes at its horizontal tangents.
static int pad_bowl(float x, float y, float width, float height, float ink) {
    if (x <= 0) return fabsf(y) <= height && fabsf(y) >= height-ink;
    const float u=x/width, v=y/height;
    const float a=x/(width-ink), b=y/(height-ink);
    return u*u+v*v <= 1.f && a*a+b*b >= 1.f;
}

static int geometric_letter(unsigned char c, float x, float y) {
    const float ax = fabsf(x), ay = fabsf(y);
    switch (c) {
    case '1':
        return ay < 4.8f && (ax < 1.53f || (ax < 3.85f && y > 2.85f) ||
            (x < 0 && y < -0.75f && fabsf(x + y * 0.68f + 3.68f) < 1.16f));
    case '3': {
        const float center = y < 0 ? -2.35f : 2.35f;
        return inside_round(x, y - center, 4.0f, 2.50f, 1.53f) &&
            !(x < 1.95f && fabsf(y - center) < 0.96f);
    }
    case '/':
        return ay < 4.75f && fabsf(x + y * 0.73f) < 1.53f;
    case 'A': {
        const float side = .18f + (y + 4.8f)*.41f;
        return ay < 4.8f && (fabsf(ax-side) < .61f ||
            (ax <= side && fabsf(y-1.42f) < .54f));
    }
    case 'B':
        if (ay > 4.8f || x < -3.27f) return 0;
        return x < -2.13f || pad_bowl(x-.12f,y+2.26f,2.95f,2.54f,1.08f) ||
               pad_bowl(x-.26f,y-2.f,3.15f,2.8f,1.08f);
    case 'E': case 'F':
        return x > -3.8f && x < 3.85f && ay < 4.75f &&
            (x < -1.55f || y < -2.6f || (ay < 1.05f && x < 2.95f) || (c == 'E' && y > 2.6f));
    case 'T':
        return ay < 4.75f && (ax < 1.15f || (ax < 4.6f && y < -2.55f));
    case 'X':
        return ay < 4.8f && fabsf(ax - ay * .724f) < .70f;
    case 'Y':
        return ay < 4.8f && ((y > .45f && ax < .57f) ||
            (y <= .74f && fabsf(ax + (y-.60f)*.65f) < .68f));
    default:
        return -1;
    }
}

static int label_mark(const uint8_t *const letters[], int length, float sx, float sy, float x, float y) {
    x = x / sx + (float)(length * 6 - 1) * 0.5f;
    y = y / sy + 3.5f;
    if (x < 0 || y < 0 || x >= (float)(length * 6 - 1) || y >= 7) return 0;
    const int col = (int)x % 6;
    return col < 5 && (letters[(int)x / 6][(int)y] & (16u >> col));
}

static int keycap_lettering(const unsigned char label[], int length, int advance,
                            float sx, float x, float y) {
    const int row = (int)floorf(y * 2 + KEYCAP_INK_BASELINE - 10);
    if (row < 0 || row >= KEYCAP_INK_SIZE) return 0;
    float pen = x / sx + advance * 0.5f + KEYCAP_INK_ORIGIN;
    for (int i = 0; i < length; ++i) {
        const unsigned glyph = label[i] - 32;
        const int col = (int)floorf(pen);
        if (col >= 0 && col < KEYCAP_INK_SIZE &&
            (keycap_ink[glyph].rows[row] & (UINT32_C(1) << col))) return 1;
        pen -= keycap_ink[glyph].advance + 1;
    }
    return 0;
}

// Continuous strokes for the small pad legends. The width is fitted to
// the cap, not to the underlying keyboard bitmap or the game font.
static float pad_segment(float x,float y,float a,float b,float c,float d) {
    const float dx=c-a, dy=d-b;
    const float t=fminf(1.f,fmaxf(0.f,((x-a)*dx+(y-b)*dy)/(dx*dx+dy*dy)));
    x-=a+dx*t; y-=b+dy*t;
    return x*x+y*y;
}
static int pad_letter(char ch,float x,float y) {
    const float ax=fabsf(x), ay=fabsf(y);
    if (ax>3.1f || ay>5.1f) return 0;
    const int left=x<-1.96f, top=y<-4.f, bottom=y>4.f;
    const int middle=ay<.55f, right=x>1.96f;
    switch(ch) {
    case 'L':return left||bottom;
    case 'T':return top||ax<.57f;
    case 'H':return left||right||middle;
    case 'E':return left||top||bottom||(middle&&x<2.2f);
    case 'A': {
        const float side=.20f+(y+5.1f)*.245f;
        return fabsf(ax-side)<.55f || (ax<side && fabsf(y-1.46f)<.52f);
    }
    case 'R':case 'B': {
        const float u=ch=='B'?ay:-y;
        return left || pad_bowl(x-.12f,u-2.28f,2.91f,2.82f,1.08f) ||
               (ch=='R' && y>=0 && fabsf(x-.08f-.48f*y)<.60f);
    }
    case 'Z':return top||bottom||pad_segment(x,y,2.25f,-4.25f,-2.25f,4.25f)<.46f;
    case '1':return ax<.66f||bottom||pad_segment(x,y,-2.05f,-2.5f,0,-4.4f)<.45f;
    case '2':return bottom || pad_segment(x,y,2.36f,-1.78f,-2.48f,3.95f)<.48f ||
         (y<=-1.42f && (right||top||(left&&y<-2.18f))&&ax+fabsf(y+3.1f)<4.35f);
    case '3':return (middle&&x>-1.45f&&x<.3f) ||
        (x<=.3f && (top||bottom)) ||
        (x>.3f && inside_round(x-.3f,ay-2.53f,2.8f,2.57f,2.5f) &&
         !inside_round(x-.3f,ay-2.53f,1.48f,1.25f,1.2f));
    case 'S': {
        // A continuous spine with matching arcs above and below the waist.
        const float u=y<0?-x:x;
        if (ay<1.6f && fabsf(ay-.46f*u)<.59f && u<1.52f) return 1;
        if (u<0) return ay>3.1f && fabsf(ay-4.54f+.112f*u*u)<.56f && u>-2.45f;
        return pad_bowl(u,ay-2.57f,3.f,2.53f,1.09f) && (ay>2.57f || u>1.06f);
    }
    case '+':return (ax<.7f&&ay<3.2f)||ay<.7f;
    case '-':return ay<.7f;
    default:return -1;
    }
}
static int pad_legend(const unsigned char *label,int count,float hw,int stick,float x,float y) {
    const float advance=fminf(stick?7.25f:8.f,(2.f*hw-4.8f)/count);
    float col=x/advance+count*.5f;
    if (col<0 || col>=count) return 0;
    return pad_letter(label[(int)col],(col-(int)col-.5f)*8.f,y*(count>=5?1.27f:stick?1.12f:1.f));
}

static int symbol_mark(uint8_t style, float x, float y) {
    if (style == PROMPT_ARROW_DOWN) y = -y;
    if (style == PROMPT_ARROW_LEFT || style == PROMPT_ARROW_RIGHT) {
        const float side = style == PROMPT_ARROW_LEFT ? x : -x;
        x = y;
        y = side;
    }
    const float ax = fabsf(x), ay = fabsf(y);
    switch (style) {
    case PROMPT_ARROW_UP: case PROMPT_ARROW_DOWN: case PROMPT_ARROW_LEFT: case PROMPT_ARROW_RIGHT:
        return (y > -4.4f && y < 4.7f && ax < .74f) ||
            (y >= -5.1f && y < -0.5f && fabsf(ax - (y + 4.1f)) < .99f);
    case PROMPT_PS_CROSS:
        return fmaxf(ax, ay) < 4.6f && fabsf(ax - ay) < .97f;
    case PROMPT_PS_CIRCLE: {
        const float radius2 = x * x + y * y;
        return radius2 > 3.65f * 3.65f && radius2 < 5.0f * 5.0f;
    }
    case PROMPT_PS_SQUARE: {
        const float edge = fmaxf(ax, ay);
        return edge > 3.3f && edge < 4.65f;
    }
    case PROMPT_PS_TRIANGLE: {
        const float side = (y + 5.7f) * 0.55f - ax;
        return y < 4.6f && side >= 0 && (side < 1.5f || y > 3.25f);
    }
    case PROMPT_DPAD:
        return (ax < 1.57f && ay < 5.4f) || (ay < 1.57f && ax < 5.4f);
    case PROMPT_PAD_MENU:
        return ax < 4.7f && (ay < 0.6f || fabsf(ay - 2.6f) < 0.6f);
    case PROMPT_PAD_VIEW:
        return (inside_round(x - 1.5f, y - 1.35f, 3.65f, 2.7f, 0.55f) &&
                !inside_round(x - 1.5f, y - 1.35f, 2.55f, 1.6f, 0.35f)) ||
               (y < -1.35f && inside_round(x + 1.8f, y + 1.45f, 3.65f, 2.7f, 0.55f) &&
                !inside_round(x + 1.8f, y + 1.45f, 2.55f, 1.6f, 0.35f));
    case PROMPT_PAD_CAPTURE:
        return ax < 4.45f && ay < 4.25f &&
            (x * x + y * y < 1.0f || ax > 3.4f || ay > 3.2f);
    case PROMPT_PAD_TOUCH:
        return inside_round(x, y, 5.6f, 3.05f, 1.15f) &&
            !inside_round(x, y, 4.45f, 1.9f, 0.45f);
    case PROMPT_PAD_HOME: {
        const int roof = y < 0 && fabsf(y - ax + 4.3f) < 0.85f;
        const int walls = y >= -0.5f && y < 3.95f && ax < 3.75f && (ax > 1.25f || y < 1.05f);
        return (roof && ax < 5.0f) || walls;
    }
    case PROMPT_PAD_SHARE:
        return symbol_mark(PROMPT_ARROW_UP, x * 1.3f, (y + 1.7f) * 1.3f) ||
            (y >= 0.4f && y < 3.8f && ax < 4.7f && (y > 2.5f || ax > 3.55f));
    case PROMPT_PAD_MIC:
        return inside_round(x, y + 1.45f, 1.75f, 2.3f, 1.0f) ||
            (y > -1.05f && inside_round(x, y + 0.4f, 3.55f, 3.15f, 2.75f) &&
             !inside_round(x, y + 0.4f, 2.35f, 2.0f, 1.5f)) || (ax < 0.55f && y > 2.0f && y < 4.35f);
    default:
        return 0;
    }
}

static int mouse_scroll_arrows(float x, float y) {
    const float ax = fabsf(x), ay = fabsf(y);
    return (ax < 0.9f && ay < 4.3f) ||
           (ay > 1.65f && ay < 5.3f && ax < 4.1f && fabsf(ax + ay - 4.8f) < 1.05f);
}

static int mouse_plate(uint8_t style, float x, float y) {
    const int side = style == PROMPT_MOUSE_X1 || style == PROMPT_MOUSE_X2;
    if (side) {
        const float tab = style == PROMPT_MOUSE_X2 ? -3.5f : 0.7f;
        if (inside_round(x + 7.45f, y - tab, 1.95f, 1.8f, 0.8f)) return 1;
        x -= 0.75f;
    }
    if (style == PROMPT_MOUSE_MOVE && fabsf(y) < 2.6f &&
        fabsf(fabsf(x) + fabsf(y) - 10.1f) < 0.8f) return 1;
    if (!inside_round(x, y, 7.35f, 9.35f, 5.85f)) return 0;

    if (style == PROMPT_MOUSE_LEFT || style == PROMPT_MOUSE_RIGHT) {
        const float half = style == PROMPT_MOUSE_LEFT ? -3.2f : 3.2f;
        if (inside_round(x - half, y + 3.80f, 2.2f, 3.35f, 1.2f)) return 0;
    } else if (style == PROMPT_MOUSE_MIDDLE) {
        if (inside_round(x, y + 3.80f, 1.9f, 3.35f, 1.5f)) return 0;
    } else if (style == PROMPT_MOUSE_WHEEL_BOTH) {
        const float ax = fabsf(x);
        return !(ax < 0.54f && y < -5.9f) && !(ax > 4.7f && fabsf(y) < 0.5f);
    } else if (style >= PROMPT_MOUSE_WHEEL_UP && style <= PROMPT_MOUSE_WHEEL_RIGHT) {
        const uint8_t arrow = PROMPT_ARROW_UP + style - PROMPT_MOUSE_WHEEL_UP;
        if (symbol_mark(arrow, x * 1.34f, (y - 3.0f) * 1.34f)) return 0;
    }
    return !(fabsf(x) < 0.54f && y < -0.52f) && fabsf(y + 0.5f) >= 0.50f;
}

static float prompt_ratio = 1.f;
static int prompt_alpha = 100;
void prompt_icon_configure(int size, int opacity) {
    prompt_ratio = fminf(100, fmaxf(60, size)) / 100.f;
    prompt_alpha = opacity < 50 ? 50 : opacity > 100 ? 100 : opacity;
}

static void draw_prompt_icon(PromptIcon icon, uint8_t *rgba, unsigned w, unsigned h, int solid_ink) {
    if (!rgba || w < 8 || h < 8 || w > 128 || h > 128 ||
        icon.style == PROMPT_ORIGINAL || icon.style >= PROMPT_STYLE_COUNT) return;

    const int mouse = icon.style == PROMPT_MOUSE_LEFT || icon.style == PROMPT_MOUSE_RIGHT ||
        (icon.style >= PROMPT_MOUSE_MIDDLE && icon.style <= PROMPT_MOUSE_MOVE) ||
        icon.style == PROMPT_MOUSE_WHEEL_BOTH;
    const int shoulder = icon.style == PROMPT_SHOULDER ||
        (icon.style >= PROMPT_PAD_MENU && icon.style <= PROMPT_PAD_TOUCH) || icon.style == PROMPT_PAD_SHARE;
    const int face = icon.style == PROMPT_FACE || icon.style == PROMPT_STICK || icon.style == PROMPT_DPAD ||
        (icon.style >= PROMPT_PS_CROSS && icon.style <= PROMPT_PS_TRIANGLE) ||
        icon.style == PROMPT_PAD_HOME || icon.style == PROMPT_PAD_MIC;
    const int text = icon.style == PROMPT_KEY || icon.style == PROMPT_FACE ||
        icon.style == PROMPT_SHOULDER || icon.style == PROMPT_STICK;
    const uint8_t *letters[sizeof icon.label];
    unsigned char label[sizeof icon.label];
    const int keyboard = icon.style == PROMPT_KEY;
    unsigned char first = 0;
    int length = 0, advance = 0;
    if (text) {
        while (length < (int)sizeof icon.label && icon.label[length]) {
            unsigned char c = (unsigned char)icon.label[length];
            if (c >= 'a' && c <= 'z') c -= 'a' - 'A';
            if (c < 32 || c > 126) c = '?';
            if (!length) first = c;
            label[length] = c;
            letters[length++] = glyphs[c - 32];
            advance += keycap_ink[c - 32].advance + 1;
        }
        if (!length) return;
    }

    // Only the artwork grows. The host quad and the owner's anchor stay fixed.
    const int pad = !keyboard && !mouse;
    const float scale = (pad ? 21.f : 24.f) / (prompt_ratio * (float)(w < h ? w : h));
    const float hh = pad ? (shoulder ? 8.25f : 9.55f) : 8.95f;
    const float room = (float)w * scale * 0.5f - (pad ? .95f : 1.8f);
    const float key_width = keyboard && length > 1 ? fmaxf(8.65f, 0.25f * advance + 2) :
                            length > 2 ? 3.0f + 3.05f * length : shoulder ? (length == 1 ? 9.5f : 12.25f) : 9.55f;
    const float hw = face ? hh : fminf(room, key_width);
    const float key_sx = fminf(0.5f, (2 * hw - 4) / fmaxf(1, (float)advance));
    const float radius = face ? hh : shoulder ? 3.8f : pad ? 3.2f : 2.3f;
    const float sx = fminf(1.65f, (2.0f * hw - 5.5f) / (float)(length > 0 ? length * 6 - 1 : 1));
    const float sy = shoulder ? 1.20f : 1.45f;

    /* The alpha-only game textures use a cutout symbol. The RGBA overlay can
     * put ink inside the cap, where it stays readable over a bright scene. */
    enum { grid = 4 };
    for (unsigned j = 0; j < h; ++j) {
        for (unsigned i = 0; i < w; ++i, rgba += 4) {
            unsigned covered = 0, ink = 0;
            int bevel = 0;
            for (int dy = 0; dy < grid; ++dy) {
                const float y = ((float)j + ((float)dy + 0.5f) / grid - (float)h * 0.5f) * scale;
                for (int dx = 0; dx < grid; ++dx) {
                    const float x = ((float)i + ((float)dx + 0.5f) / grid - (float)w * 0.5f) * scale;
                    if (mouse) {
                        if (mouse_plate(icon.style, x, y)) {
                            const int arrow = icon.style == PROMPT_MOUSE_WHEEL_BOTH && mouse_scroll_arrows(x, y);
                            covered += !arrow;
                            ink += solid_ink && arrow;
                        }
                    } else if (inside_round(x, y, hw, hh, radius)) {
                        const int line = text && pad && length == 1 ? geometric_letter(first, x*.87f, y*.87f) : -1;
                        const int legend = text && pad && (shoulder || icon.style==PROMPT_STICK)
                            ? pad_legend(label,length,hw,icon.style==PROMPT_STICK,x,y) : -1;
                        const int cutout = keyboard ? keycap_lettering(label, length, advance - 1, key_sx, x, y) :
                            legend >= 0 ? legend : line >= 0 ? line :
                            text && (shoulder || icon.style == PROMPT_STICK) ?
                                keycap_lettering(label, length, advance-1, key_sx, x, y*(shoulder?.88f:1.04f)) :
                            text ? label_mark(letters, length, sx, sy, x, y) :
                            symbol_mark(icon.style, x*.86f, y*.86f);
                        if (pad && !cutout && solid_ink) {
                            const int rim = !inside_round(x,y,hw-.9f,hh-.9f,radius-.9f);
                            bevel += rim ? (int)(-12.f-y*4.4f) : (int)(-y*1.35f);
                        }
                        covered += !cutout;
                        ink += solid_ink && cutout;
                    }
                }
            }
            const unsigned total = covered + ink;
            rgba[0] = total ? (uint8_t)((184 * covered + 24 * ink) / total) : 0;
            rgba[1] = total ? (uint8_t)((205 * covered + 33 * ink) / total) : 0;
            rgba[2] = total ? (uint8_t)((218 * covered + 40 * ink) / total) : 0;
            if (bevel && total) {
                for (unsigned c=0;c<3;c++)
                    rgba[c]=(uint8_t)(rgba[c]+bevel/(int)total);
            }
            rgba[3] = (uint8_t)((total * 255 * prompt_alpha / 100 + grid * grid / 2) / (grid * grid));
        }
    }
}

void prompt_icon_draw(PromptIcon icon, uint8_t *rgba, unsigned w, unsigned h) {
    draw_prompt_icon(icon, rgba, w, h, 0);
}

void prompt_icon_draw_hud(PromptIcon icon, uint8_t *rgba, unsigned w, unsigned h) {
    draw_prompt_icon(icon, rgba, w, h, 1);
}
