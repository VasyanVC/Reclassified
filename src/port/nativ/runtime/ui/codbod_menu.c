#include "codbod_gxp_version.h"
#include "codbod_menu.h"
#include "codbod_target_cursor.h"
#include "gfx.h"
#include "overlay.h"
#include "padbind.h"
#include "prompt_icon.h"
#include "rt.h"
#include "settings.h"

#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { MAX_ROWS = 16, MAX_PROMPTS = 12, ACTIVATE = 0x4000, BACK = 0x2000, START = 8,
       UP = 0x10, RIGHT = 0x20, DOWN = 0x40, LEFT = 0x80 };
typedef struct { float left, right, top, bottom; } MenuRect;
typedef struct { MenuRect rect; int action; } MenuPrompt;
typedef struct {
    MenuRect selected, rows[MAX_ROWS];
    MenuPrompt prompts[MAX_PROMPTS];
    unsigned count, prompt_count;
    int title, modal, settings;
    float start_x, start_y;
    uint64_t stamp, context;
} MenuLayout;

extern void (*gfx_menu_observe)(const GfxTarget *, const GfxDraw *);
extern void (*gfx_menu_present)(void);
extern int codbod_menu_prompt_action(const GfxTexture *);
extern PromptIcon window_codbod_menu_icon(int action);
static MenuLayout pending, live;
static int cursor_owned, saw_menu, saw_play;
static pthread_mutex_t layout_lock = PTHREAD_MUTEX_INITIALIZER;
static uint32_t buttons;
static int trace, cursor_enabled;
static uint64_t pulse_end, next_pulse;
static struct {
    uint64_t context, until, wait_until;
    float row, previous;
    uint32_t action;
    int target, repeats;
} request;
static float wheel_fraction, wheel_row;
static uint64_t wheel_context;
static int bind_title_start(const GfxTarget *target, const GfxDraw *draw, GfxDraw *bound);

static uint64_t hash_region(uint32_t address, size_t count) {
    uint64_t value = 14695981039346656037ull;
    const uint8_t *bytes = G(address);
    for (size_t i = 0; i < count; i++) value = (value ^ bytes[i]) * 1099511628211ull;
    return value;
}

static int rect_at(const GfxDraw *d, MenuRect *rect) {
    float box[6];
    if (!gfx_draw_clip_bounds(d, 40, box) || box[4] < 0.999f || box[5] > 1.001f) return 0;
    *rect = (MenuRect){d->vp_xoff + box[0]*d->vp_xscale, d->vp_xoff + box[1]*d->vp_xscale,
                       d->vp_yoff + box[3]*d->vp_yscale, d->vp_yoff + box[2]*d->vp_yscale};
    return 1;
}

static int list_row(MenuRect r) {
    const float h = r.bottom - r.top, w = r.right - r.left;
    return h >= 18 && h <= 65 && w >= 140 && w <= 780 && r.left >= 8 && r.right <= 960 && r.top >= 28 && r.bottom <= 544;
}

static float mid_y(MenuRect rect) { return (rect.top + rect.bottom) * 0.5f; }
static int has_point(MenuRect r, float x, float y) { return x >= r.left && x < r.right && y >= r.top && y < r.bottom; }

static int settings_row(MenuRect row) {
    /* The guest settings list places five wide option rows on a 51-pixel pitch. */
    const float i = roundf((mid_y(row) - 95) / 51);
    return row.left >= 24 && row.left <= 40 && row.right >= 925 && row.right <= 960 &&
           row.bottom - row.top >= 43 && row.bottom - row.top <= 51 &&
           i >= 0 && i < 5 && fabsf(mid_y(row) - (95 + 51 * i)) <= 3;
}

static int same_column(MenuRect row, MenuRect selected) {
    return fabsf(row.left - selected.left) < 3 && fabsf(row.right - selected.right) < 24 &&
           fabsf((row.bottom - row.top) - (selected.bottom - selected.top)) < 3;
}

static int row_slice(const GfxDraw *draw, unsigned offset, unsigned count, MenuRect *rect) {
    GfxDraw slice = *draw;
    slice.count = count;
    slice.indices += offset * (slice.index_format ? 4u : 2u);
    return rect_at(&slice, rect) && list_row(*rect);
}

static void observe_modal_rows(const GfxDraw *draw) {
    /* A highlighted row takes 99 indices, regular rows take 30. Each row has its own bounds. */
    for (unsigned offset = 0; offset + 99 <= draw->count; offset += 30) {
        MenuRect rect;
        if (!row_slice(draw, offset, 99, &rect) || rect.left < 175) continue;
        pending.selected = rect;
        for (unsigned i = 0; i < draw->count && pending.count < MAX_ROWS;) {
            if (i == offset) { i += 99; continue; }
            if (row_slice(draw, i, 30, &rect)) pending.rows[pending.count++] = rect;
            i += 30;
        }
        return;
    }
}

static void publish_layout(void) {
    const int selected = pending.settings || list_row(pending.selected);
    if (!selected && !pending.title && !pending.modal) return;
    MenuLayout layout = {.selected = pending.selected, .title = !selected && pending.title && !pending.modal,
                         .modal = pending.modal, .settings = pending.settings, .stamp = SDL_GetTicksNS()};
    if (layout.title) {
        layout.start_x = pending.start_x;
        layout.start_y = pending.start_y;
    }
    layout.prompt_count = pending.prompt_count;
    memcpy(layout.prompts, pending.prompts, layout.prompt_count * sizeof layout.prompts[0]);
    if (layout.settings) {
        for (int i = 0; i < 5; i++)
            layout.rows[layout.count++] = (MenuRect){30, 940, 72 + 51 * i, 119 + 51 * i};
    } else if (selected) {
        layout.rows[layout.count++] = pending.selected;
        for (unsigned i = 0; i < pending.count && layout.count < MAX_ROWS; i++) {
            MenuRect row = pending.rows[i];
            if (same_column(row, pending.selected) && fabsf(mid_y(row) - mid_y(pending.selected)) > 8)
                layout.rows[layout.count++] = row;
        }
    }
    pthread_mutex_lock(&layout_lock);
    layout.context = live.context;
    if (!live.stamp || layout.stamp - live.stamp > 170000000u ||
        layout.title != live.title || layout.modal != live.modal || layout.settings != live.settings ||
        fabsf(layout.selected.left - live.selected.left) > 3)
        ++layout.context;
    live = layout;
    pthread_mutex_unlock(&layout_lock);
    saw_menu = 1;
}

static void publish_cursor_owner(void) {
    /* A menu can be drawn over a gameplay scene. Resolve ownership at the
     * present boundary and keep it through fades with neither kind of draw. */
    if (saw_menu || saw_play) {
        __atomic_store_n(&cursor_owned, saw_menu, __ATOMIC_RELAXED);
        if (!saw_menu) {
            pthread_mutex_lock(&layout_lock);
            live.stamp = 0;
            pthread_mutex_unlock(&layout_lock);
        }
    }
    saw_menu = saw_play = 0;
}

static void observe_menu(const GfxTarget *target, const GfxDraw *d) {
    if (!d) {
        if (target) memset(&pending, 0, sizeof pending);
        else publish_layout();
        return;
    }
    if (target->width != 960 || target->height != 544 || !d->viewport_set || d->viewport_disabled ||
        fabsf(d->vp_xscale - 480) > 0.5f || fabsf(d->vp_yscale + 272) > 0.5f) return;

    const GfxTexture *t = &d->tex[0];
    if (!saw_play && codbod_menu_owns_cursor() && gfx_codbod_map_frame(d)) {
        MenuRect rect;
        if (rect_at(d, &rect) && rect.left >= -40 && rect.right <= 220 &&
            rect.top >= -18 && rect.bottom <= 242) saw_play = 1;
    }
    /* The modal dims the frame before drawing its buttons. Never click the rows behind it. */
    if (d->vprog == CODBOD_GXP(0x8196f650u, 0x81960380u) && d->fprog == CODBOD_GXP(0x81978c40u, 0x81969960u) && d->count == 120 &&
        t->width == 512 && t->height == 256 && t->format >> 24 == 0x85) {
        MenuRect rect;
        if (rect_at(d, &rect) && rect.left < 1 && rect.right > 959 && rect.top < 1 && rect.bottom > 543) {
            pending.modal = 1;
            pending.settings = 0;
            pending.selected = (MenuRect){0};
            pending.count = 0;
            pending.prompt_count = 0;
        }
    }
    if (pending.prompt_count < MAX_PROMPTS && (d->count == 6 || d->count == 30)) {
        const int action = codbod_menu_prompt_action(t);
        MenuRect rect;
        if (action >= 0 && rect_at(d, &rect) && rect.bottom - rect.top >= 8 && rect.bottom - rect.top <= 56)
            pending.prompts[pending.prompt_count++] = (MenuPrompt){rect, action};
    }
    const int list_highlight = !pending.modal && d->vprog == CODBOD_GXP(0x8196f650u, 0x81960380u) && d->fprog == CODBOD_GXP(0x819787e0u, 0x81969500u);
    const int modal_highlight = d->vprog == CODBOD_GXP(0x8196f870u, 0x819605a0u) && d->fprog == CODBOD_GXP(0x819788d0u, 0x819695f0u) && d->indices &&
                                d->count >= 99 && d->count <= 99 + 30 * (MAX_ROWS - 1) &&
                                (d->count - 99) % 30 == 0;
    if ((list_highlight || modal_highlight) && t->data &&
        t->width == 64 && t->height == 64 && t->format >> 24 == 0x85 &&
        hash_region(t->data, 2048) == 0x904874574fa8ba45ull) {
        /* UI_MNU_Item_Over, 64x64 swizzled BC1. */
        if (modal_highlight) {
            pending.modal = 1;
            pending.settings = 0;
            pending.selected = (MenuRect){0};
            pending.count = 0;
            observe_modal_rows(d);
        } else {
            MenuRect rect;
            if (rect_at(d, &rect)) {
                if (d->count == 69 && settings_row(rect)) {
                    pending.settings = 1;
                    pending.selected = rect;
                } else if (list_row(rect)) {
                    pending.settings = 0;
                    pending.selected = rect;
                }
            }
        }
    } else if (t->data && t->width == 1024 && t->height == 256 && t->format >> 24 == 0x87 &&
               hash_region(t->data + 72704, 512) == 0xeaa134e24af58261ull) {
        /* The native title splash uses UI_MNU_Logo_CallOfDuty. */
        MenuRect rect;
        if (rect_at(d, &rect) && rect.right - rect.left > 300 && rect.top < 300)
            pending.title = 1;
    } else if (((d->vprog == CODBOD_GXP(0x81970a70u, 0x81961790u) && d->fprog == CODBOD_GXP(0x81973d10u, 0x81964a30u)) ||
                (d->vprog == CODBOD_GXP(0x81970540u, 0x81961270u) && d->fprog == CODBOD_GXP(0x81973b10u, 0x81964830u))) && d->indices &&
               d->count >= 30 && d->count <= 30 * MAX_ROWS && d->count % 30 == 0) {
        /* Regular batches and separately drawn rows with badges use 30 indices per row. */
        for (unsigned off = 0; off < d->count && pending.count < MAX_ROWS; off += 30) {
            MenuRect rect;
            if (row_slice(d, off, 30, &rect)) pending.rows[pending.count++] = rect;
        }
    }
}

void codbod_menu_init(void) {
    const char *title = getenv("RECOMP_TITLE");
    if (title && !strcmp(title, "PCSB00232")) {
        cursor_enabled = settings_int("codbod_menu_cursor", 1);
        trace = getenv("RECOMP_CODBOD_MENU_TRACE") != NULL;
        __atomic_store_n(&cursor_owned, cursor_enabled, __ATOMIC_RELAXED);
        gfx_menu_observe = observe_menu;
        gfx_menu_present = cursor_enabled ? publish_cursor_owner : NULL;
        gfx_codbod_title_bind = bind_title_start;
    }
}

static MenuLayout observed_layout(void) {
    MenuLayout result = {0};
    if (!gfx_menu_observe) return result;
    pthread_mutex_lock(&layout_lock);
    result = live;
    pthread_mutex_unlock(&layout_lock);
    /* The title may still be on screen during shader or capture stalls.
       Gameplay ownership clears the stamp at present, independently of this timeout. */
    const uint64_t ttl = result.title && result.start_x ? 750000000u : 170000000u;
    if (!result.stamp || SDL_GetTicksNS() - result.stamp > ttl) result.stamp = 0;
    return result;
}

/* Observing title glyphs must not enable mouse ownership or menu input. */
static MenuLayout menu_layout(void) {
    return cursor_enabled ? observed_layout() : (MenuLayout){0};
}

int codbod_menu_active(void) { return menu_layout().stamp != 0; }
int codbod_menu_owns_cursor(void) { return __atomic_load_n(&cursor_owned, __ATOMIC_RELAXED); }

int codbod_menu_start_prompt(float *x, float *y) {
    const MenuLayout menu = observed_layout();
    if (!menu.stamp || !menu.title || !menu.start_x) return 0;
    *x = menu.start_x;
    *y = menu.start_y;
    return 1;
}

static int bind_title_start(const GfxTarget *target, const GfxDraw *draw, GfxDraw *bound) {
    if (target->width != 960 || target->height != 544 ||
        !draw->viewport_set || draw->viewport_disabled || draw->vp_xscale != 480 || draw->vp_yscale != -272 ||
        draw->vprog != CODBOD_GXP(0x8196cd40u, 0x8195da70u) || draw->fprog != CODBOD_GXP(0x8197bf30u, 0x8196cc50u) || draw->tex[0].format != 0x7000 ||
        draw->count < 48 || draw->count > 192 || draw->count % 6 || (!overlay_draws_hud() && !getenv("RECOMP_OVERLAY_DUMP"))) return 0;
    MenuRect text, suffix, prefix;
    if (!rect_at(draw, &text) || text.top < 354 || text.top > 372 || text.bottom > 408 ||
        fabsf((text.left + text.right) * .5f - 480) > 8 ||
        !window_codbod_menu_icon(PBA_START).style) return 0;

    /* Scaleform omits spaces. Preserve the localized verb and center it with
       the current binding, including captions where START precedes a noun. */
    const char *edition = getenv("RECOMP_CODBOD_EDITION");
    if (edition && !strcmp(edition, "PCSG00135")) {
        /* The Japanese 1.02 caption starts with START. The localized logo
         * has different artwork, so require the exact measured text run. */
        if (draw->count != 96 || fabsf(text.left - 204) > 2 || fabsf(text.right - 752) > 2 ||
            fabsf(text.top - 360) > 2 || fabsf(text.bottom - 397) > 2) return 0;
        GfxDraw key = *draw;
        key.count = 30;
        *bound = *draw;
        bound->count -= key.count;
        bound->indices += key.count * (draw->index_format ? 4u : 2u);
        if (!rect_at(&key, &prefix) || !rect_at(bound, &suffix) ||
            prefix.left != text.left || suffix.right != text.right ||
            fabsf(prefix.right - 340) > 5 || fabsf(suffix.left - 344) > 5) return 0;
        const float gap = 9, key_width = 49;
        const float shift = 480 - (suffix.left + suffix.right - gap - key_width) * .5f;
        bound->vp_xoff += shift;
        pending.title = 1;
        pending.start_x = suffix.left + shift - gap - key_width * .5f;
        pending.start_y = mid_y(suffix) + 2.5f;
        return 1;
    }
    if (!pending.title && !observed_layout().title) return 0;
    if (edition && (!strcmp(edition, "PCSE00097") || !strcmp(edition, "PCSB00213"))) {
        unsigned glyphs;
        switch (draw->count / 6) {
        case 19: glyphs = 5; break;  /* Press */
        case 24: glyphs = 10; break; /* Drücken Sie */
        case 23: glyphs = 10; break; /* Appuyez sur */
        case 17: glyphs = 5; break;  /* Premi */
        case 18: glyphs = 5; break;  /* Pulsa */
        default: return 0;
        }
        *bound = *draw;
        bound->count = glyphs * 6;
        if (!rect_at(bound, &prefix)) return 0;
        const float gap = 9, key_width = 49;
        const float shift = 480 - (prefix.left + prefix.right + gap + key_width) * .5f;
        bound->vp_xoff += shift;
        pending.title = 1;
        pending.start_x = prefix.right + shift + gap + key_width * .5f;
        pending.start_y = mid_y(prefix) + 2.5f;
        return 1;
    }
    /* Other supported captions end with the five aligned START glyphs. */
    GfxDraw tail = *draw;
    tail.count = 30;
    tail.indices += (draw->count - tail.count) * (draw->index_format ? 4u : 2u);
    *bound = *draw;
    bound->count -= tail.count;
    if (!rect_at(bound, &prefix) || !rect_at(&tail, &suffix) || suffix.left - prefix.right < 4 ||
        suffix.right - suffix.left < 82 || suffix.right - suffix.left > 110 ||
        fabsf(suffix.top - text.top) > 2 || suffix.right != text.right) return 0;
    const float gap = 9, key_width = 49;
    const float shift = (suffix.right - prefix.right - gap - key_width) * .5f;
    bound->vp_xoff += shift;
    pending.title = 1;
    pending.start_x = prefix.right + shift + gap + key_width * .5f;
    pending.start_y = mid_y(suffix) + 2.5f;
    return 1;
}

static void pulse(uint32_t button, uint64_t now) {
    __atomic_store_n(&buttons, button, __ATOMIC_RELEASE);
    /* The guest menu also runs at 30 Hz. Give it a complete frame in each state. */
    pulse_end = now + 42;
    next_pulse = pulse_end + 62;
    if (trace) fprintf(stderr, "    CoD menu: button %#x\n", button);
}

void codbod_menu_cancel_request(void) {
    request.until = 0;
    wheel_fraction = 0;
}

static void queue(const MenuLayout *menu, const MenuRect *row, uint32_t action, int repeats, uint64_t now) {
    request.context = menu->context;
    request.target = row != NULL;
    request.row = row ? mid_y(*row) : 0;
    request.action = action;
    request.repeats = repeats;
    request.until = now + 900;
    request.wait_until = 0;
}

static const MenuRect *row_at(const MenuLayout *menu, float x, float y) {
    for (unsigned i = 0; i < menu->count; i++)
        if (has_point(menu->rows[i], x, y)) return &menu->rows[i];
    return NULL;
}

static int wheel_hits_list(const MenuLayout *menu, float x, float y) {
    if (!menu->count || x < menu->selected.left || x >= menu->selected.right) return 0;
    float top = menu->selected.top, bottom = menu->selected.bottom;
    for (unsigned i = 0; i < menu->count; i++) {
        top = fminf(top, menu->rows[i].top);
        bottom = fmaxf(bottom, menu->rows[i].bottom);
    }
    return y >= top && y < bottom;
}

static uint32_t prompt_button(int action) {
    static const uint32_t bits[] = {
        [PBA_CROSS] = ACTIVATE, [PBA_CIRCLE] = BACK, [PBA_SQUARE] = 0x8000, [PBA_TRIANGLE] = 0x1000,
        [PBA_L] = 0x100, [PBA_R] = 0x200, [PBA_UP] = UP, [PBA_DOWN] = DOWN,
        [PBA_LEFT] = LEFT, [PBA_RIGHT] = RIGHT,
    };
    return (unsigned)action < sizeof bits / sizeof bits[0] ? bits[action] : 0;
}

int codbod_menu_has_prompt(int action) {
    const MenuLayout menu = menu_layout();
    for (unsigned i = 0; menu.stamp && i < menu.prompt_count; i++)
        if (menu.prompts[i].action == action) return 1;
    return 0;
}

void codbod_menu_click(float x, float y, int back) {
    const MenuLayout menu = menu_layout();
    const uint64_t time = SDL_GetTicks();
    if (!menu.stamp) return;
    if (trace) fprintf(stderr, "    CoD menu: click %.1f,%.1f back %d title %d modal %d settings %d rows %u selected %.1f,%.1f..%.1f,%.1f\n",
                       x, y, back, menu.title, menu.modal, menu.settings, menu.count,
                       menu.selected.left, menu.selected.top, menu.selected.right, menu.selected.bottom);
    codbod_menu_cancel_request();
    if (menu.title) {
        if (!back && has_point((MenuRect){260, 700, 340, 438}, x, y)) queue(&menu, NULL, START, 1, time);
        return;
    }
    if (back) {
        queue(&menu, NULL, BACK, 1, time);
        return;
    }
    const MenuRect *row = row_at(&menu, x, y);
    if (row) {
        const uint32_t action = !menu.settings ? ACTIVATE :
            x >= 426 && x <= 469 ? LEFT : x >= 873 && x <= 918 ? RIGHT : 0;
        queue(&menu, row, action, 1, time);
        return;
    }
    for (unsigned i = 0; i < menu.prompt_count; i++) {
        MenuRect hit = menu.prompts[i].rect;
        hit.right = fminf(960, hit.right + 155);
        for (unsigned j = 0; j < menu.prompt_count; j++) {
            const MenuRect next = menu.prompts[j].rect;
            if (next.left >= menu.prompts[i].rect.right && fabsf(mid_y(next) - mid_y(hit)) < 12)
                hit.right = fminf(hit.right, next.left);
        }
        const uint32_t button = prompt_button(menu.prompts[i].action);
        if (button && has_point(hit, x, y)) {
            queue(&menu, NULL, button, 1, time);
            return;
        }
    }
}

void codbod_menu_wheel(float x, float y, float amount) {
    const MenuLayout menu = menu_layout();
    if (!menu.stamp || menu.title || !isfinite(amount) || !amount) return;
    const MenuRect *row = menu.settings ? row_at(&menu, x, y) : NULL;
    if (menu.settings ? !row : !wheel_hits_list(&menu, x, y)) {
        wheel_fraction = 0;
        return;
    }
    const float row_y = menu.settings ? mid_y(*row) : 0;
    if (wheel_context != menu.context || wheel_row != row_y || wheel_fraction * amount < 0)
        wheel_fraction = 0;
    wheel_context = menu.context;
    wheel_row = row_y;
    wheel_fraction += fmaxf(-8, fminf(8, amount));
    const int steps = (int)wheel_fraction;
    if (!steps) return;
    wheel_fraction -= steps;
    const uint32_t direction = menu.settings ? (steps > 0 ? RIGHT : LEFT) : (steps > 0 ? UP : DOWN);
    const uint64_t now = SDL_GetTicks();
    int repeats = abs(steps);
    if (request.until && request.context == menu.context && request.action == direction &&
        request.target == menu.settings && (!request.target || request.row == row_y)) {
        repeats += request.repeats;
        request.repeats = repeats < 8 ? repeats : 8;
        request.until = now + 900;
    } else {
        queue(&menu, row, direction, repeats, now);
    }
    if (trace) fprintf(stderr, "    CoD menu: wheel %.1f,%.1f steps %d settings %d action %#x\n",
                       x, y, steps, menu.settings, direction);
}

void codbod_menu_tick(int enabled) {
    if (!gfx_menu_observe) return;
    const uint64_t time = SDL_GetTicks();
    if (!enabled) codbod_menu_cancel_request();
    if (pulse_end && (!enabled || time >= pulse_end)) {
        __atomic_store_n(&buttons, 0, __ATOMIC_RELEASE);
        pulse_end = 0;
    }
    if (!request.until || time < next_pulse) return;
    const MenuLayout menu = menu_layout();
    if (time > request.until || !menu.stamp || menu.context != request.context) {
        codbod_menu_cancel_request();
        return;
    }
    if (request.target) {
        const float selected = mid_y(menu.selected);
        if (time < request.wait_until && fabsf(selected - request.previous) <= 6) return;
        const float delta = request.row - selected;
        if (fabsf(delta) > 6) {
            request.previous = selected;
            request.wait_until = time + 125;
            pulse(delta > 0 ? DOWN : UP, time);
            return;
        }
    }
    if (request.action) pulse(request.action, time);
    if (--request.repeats <= 0) request.until = 0;
}

uint32_t codbod_menu_buttons(void) { return __atomic_load_n(&buttons, __ATOMIC_ACQUIRE); }

static float bracket_distance(float x, float y) {
    const float r = CODBOD_TARGET_RADIUS, inner = r - CODBOD_TARGET_ARM;
    const float cx = fmaxf(inner, fminf(r, x)), cy = fmaxf(inner, fminf(r, y));
    return fminf(hypotf(x - cx, y - r), hypotf(x - r, y - cy));
}

SDL_Cursor *codbod_menu_make_cursor(void) {
    enum { SIZE = 2 * CODBOD_TARGET_RADIUS + 7, GRID = 4, CENTER = SIZE / 2 };
    uint8_t rgba[SIZE * SIZE * 4] = {0};
    for (unsigned yy = 0; yy < SIZE; yy++) for (unsigned xx = 0; xx < SIZE; xx++) {
        unsigned colour[3] = {0}, alpha = 0;
        for (unsigned j = 0; j < GRID; j++) for (unsigned i = 0; i < GRID; i++) {
            const float x = fabsf((float)xx - CENTER + (i + 0.5f) / GRID - .5f);
            const float y = fabsf((float)yy - CENTER + (j + 0.5f) / GRID - .5f);
            const float bracket = bracket_distance(x, y), dot = hypotf(x, y);
            if (bracket <= 1.f || dot <= 1.7f) {
                alpha += 255;
                colour[0] += 255 * CODBOD_TARGET_R;
                colour[1] += 255 * CODBOD_TARGET_G;
                colour[2] += 255 * CODBOD_TARGET_B;
            } else if (bracket <= 2.f || dot <= 3.f) {
                alpha += CODBOD_TARGET_EDGE_ALPHA;
                colour[0] += CODBOD_TARGET_EDGE_ALPHA * CODBOD_TARGET_EDGE_R;
                colour[1] += CODBOD_TARGET_EDGE_ALPHA * CODBOD_TARGET_EDGE_G;
                colour[2] += CODBOD_TARGET_EDGE_ALPHA * CODBOD_TARGET_EDGE_B;
            }
        }
        if (alpha) {
            uint8_t *pixel = rgba + 4*(yy * SIZE + xx);
            for (unsigned i = 0; i < 3; i++) pixel[i] = (uint8_t)(colour[i] / alpha);
            pixel[3] = (uint8_t)(alpha / (GRID * GRID));
        }
    }
    SDL_Surface *surface = SDL_CreateSurfaceFrom(SIZE, SIZE, SDL_PIXELFORMAT_RGBA32, rgba, SIZE * 4);
    if (!surface) return NULL;
    SDL_Cursor *cursor = SDL_CreateColorCursor(surface, CENTER, CENTER);
    SDL_DestroySurface(surface);
    return cursor;
}
