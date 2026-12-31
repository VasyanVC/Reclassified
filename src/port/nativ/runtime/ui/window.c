/*
 * The host window (SDL3): shows presented frames and turns keyboard and gamepad input into the
 * Vita's controller state. SDL wants the process's main thread, so in windowed mode the game runs
 * on its own thread (window_run) and hands each frame over through a shared buffer. Presentation
 * goes through SDL's GPU API (SDL_GPU): the software backend's frame is uploaded as a sampled
 * texture and blitted to the swapchain. This also stands up the SDL_GPUDevice/SDL_Window that a
 * future RECOMP_GFX=gpu backend (gfx_gpu.c) will render into directly instead of blitting.
 *
 * keys: arrows d-pad, Z cross, X circle, A square, S triangle, Enter start, Backspace select,
 *       Q/W L/R triggers; any SDL gamepad (A/B/X/Y as cross/circle/square/triangle); F1 cycles the
 *       performance overlay off / basic (FPS + frame time) / full (metrics.c); F10 (or a gamepad's
 *       Back+Start held together, or its Guide button) opens/closes the in-game menu (overlay.c*,
 *       Dear ImGui), Escape also closes it -- while it's open every key/mouse/gamepad event above
 *       goes to the menu instead, not the game (see the event loop's own comment on why). The mouse
 *       resting at the window's top edge slides the menu BAR down (overlay.cpp: the same settings,
 *       without pausing; every item shows its hotkey); mouse events always reach ImGui so it can see
 *       that hover, and one it captures (the bar, a menu, the pull tab) is never a touch. Escape
 *       hides the bar. The OS cursor hides after a few seconds still over the picture (overlay.cpp).
 * env:  RECOMP_HEADLESS=1   no window (tests, the checker); RECOMP_SCALE=n window scale (default 1)
 *       RECOMP_RENDER_SCALE=n the GPU backend's internal resolution (1-6, default 1; F2 cycles them: gfx_gpu.c)
 *       RECOMP_OSD=0|1|2    the overlay's level at start-up (default 0: see metrics.c and window_present_gpu's own comment on why the GPU path doesn't default it on)
 *       RECOMP_METRICS=1    one performance line to stderr a second (metrics.c), with or without a window
 *       RECOMP_OSD_DUMP=f   writes the overlay's own bitmap to f once, to check the font (see metrics.c)
 *       RECOMP_OVERLAY_DUMP=f.ppm  headless: renders the in-game menu once, open, over the next
 *                           presented frame, into an offscreen texture, and writes it to f -- so the
 *                           menu can be looked at without a screen (see overlay_dump_maybe below)
 *       RECOMP_OVERLAY_DUMP_UI=menu|menu:<tab>|bar|Game|View|Controls|Help|toast|intro[:pad|:touch][@<s>]|quit|layout[,...]  what that dump
 *                           shows (overlay.h: overlay_render_forced); several, comma-separated, write
 *                           one file each, f_<name>.ppm
 */
#include <SDL3/SDL.h>
#include "gpulock.h"   /* every SDL submit/fence call below is the locked one: Homebrew SDL 3.4.16's Metal fence race, see that header */
#include "gfx.h"
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "rt.h"
#include "hle.h"
#include "metrics.h"
#include "settings.h"
#include "overlay.h"
#include "padbind.h"
#include "prompt_icon.h"
#include "codbod_menu.h"
#include "codbod_cutscene.h"
#include "codbod_display_options.h"
#include "codbod_hud_layout.h"
#include "codbod_canvas.h"
#include "codbod_qol_hud.h"
#include "codbod_rumble.h"
#include "cascade_bindings.h"
#include "framegen/framegen.h"

enum { SELECT = 0x1, START = 0x8, UP = 0x10, RIGHT = 0x20, DOWN = 0x40, LEFT = 0x80, LTRIG = 0x100, RTRIG = 0x200,
       TRIANGLE = 0x1000, CIRCLE = 0x2000, CROSS = 0x4000, SQUARE = 0x8000,
       /* a PS TV's pad only (window_input_pad2; the handheld's reads never see them): the stick clicks, and its L2/R2 here
        * (0x100/0x200 in its reads, where LTRIG/RTRIG become its L1/R1) */
       L3 = 0x2, R3 = 0x4, L1 = 0x400, R1 = 0x800, PAD_L2 = 0x10000, PAD_R2 = 0x20000 };

void (*window_f9)(void);   /* F9: set by a VERIFY build (verify.c's count window); none otherwise */
void (*window_f6)(void);   /* F6: set by a VERIFY build (verify.c's 60/30 A/B capture); none otherwise */
static uint64_t now_us(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return (uint64_t)t.tv_sec * 1000000 + t.tv_nsec / 1000; }   /* metrics.c: the window loop's own upload/blit cost */

static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
static uint8_t *frame;                 /* RGBA, the latest presented frame */
static uint32_t fw, fh, new_frame;
static volatile uint32_t buttons;
static volatile uint8_t sticks[4] = {128, 128, 128, 128};
/* a pad's sticks as it reports them, and through the deadzone ("stick_deadzone", 0-0.5: Settings, Controls; issue #8) into
 * sticks[]: radial, and rescaled so the zone's edge is the stick at rest and full tilt stays full tilt -- a worn pad's drift
 * kept from turning the camera or walking the player. 0 (the default): the pad's own values, as before */
static int16_t pad_raw[4];
static float codbod_pad_look_scale[2] = {1.0f, 1.0f};
static int codbod_pad_camera_active;
static void pad_sticks(int only) {   /* (only: the stick whose axis moved, 0 left 1 right; -1 both) */
	static float dz = -1; static uint64_t at; const uint64_t t = now_us();
	if (dz < 0 || t - at > 500000) { at = t; dz = (float)settings_float("stick_deadzone", 0.0); if (!(dz > 0)) dz = 0; if (dz > 0.5f) dz = 0.5f; }
	for (int s = 0; s < 4; s += 2) {
		if (only >= 0 && s != 2 * only) continue;
		if (!(dz > 0)) { sticks[s] = (uint8_t)((pad_raw[s] + 32768) >> 8); sticks[s + 1] = (uint8_t)((pad_raw[s + 1] + 32768) >> 8); continue; }
		float x = pad_raw[s] / 32768.0f, y = pad_raw[s + 1] / 32768.0f, m = sqrtf(x * x + y * y);
		const float k = m <= dz ? 0 : (m - dz) / (1 - dz) / m;
		for (int i = 0; i < 2; i++) {
			long v = lroundf((i ? y : x) * k * 32768.0f); if (v < -32768) v = -32768; if (v > 32767) v = 32767;
			sticks[s + i] = (uint8_t)((v + 32768) >> 8);
		}
	}
}
static int active;
static int self_paced; static uint64_t last_paced_us;   /* a present mode that doesn't wait for vsync: the present loop paces itself */
static Uint32 frame_ready_event;
static void wake_present_loop(void) {
	if (frame_ready_event) {
		SDL_Event event = { .type = frame_ready_event };
		SDL_PushEvent(&event);
	}
}
static SDL_GPUPresentMode base_pm = SDL_GPU_PRESENTMODE_VSYNC;   /* the present mode chosen at start (frame generation asks for vsync while it is on) */
static volatile int touch_down, touch_x, touch_y;   /* the mouse as the front touch panel (1920x1088) */
/* Gamepad touch -- the agreed scheme (memory: input-touch-mapping-design): the triggers are L and R;
 * the bumpers are touch modifiers. A DS4/DualSense touchpad's fingers touch the front panel finger
 * for finger, or the rear one when RB is held as the finger lands (it stays on that panel until it
 * lifts). Holding LB (front) or RB (rear) on any pad turns the sticks into a cursor on that panel
 * (either one moves it) and Cross into the touch (hold to drag); the game sees both sticks centred meanwhile,
 * and a marker shows where the cursor is (overlay_marks). The right mouse button touches the rear
 * panel as the left one does the front. Panels: front 0..1919 x 0..1087, rear 0..1919 x 108..889
 * (display.c's sceTouchGetPanelInfo). Written by this thread, read by the game's through
 * window_touch_contacts. */
enum { TP_FINGERS = 2, REAR_Y0 = 108, REAR_Y1 = 889 };
static volatile int tp_down[TP_FINGERS], tp_port[TP_FINGERS], tp_x[TP_FINGERS], tp_y[TP_FINGERS];
/* a touchscreen's own fingers (screen_finger): the front panel where each touches the picture, the rear with RB held as it lands */
enum { ST_FINGERS = 6 };
static volatile int st_down[ST_FINGERS], st_port[ST_FINGERS], st_x[ST_FINGERS], st_y[ST_FINGERS]; static SDL_FingerID st_id[ST_FINGERS];
/* A contact the game must see. It reads the panels once a frame, and a trackpad's tap-to-click (or a quick tap of a touchpad)
 * goes down and up within a few milliseconds: between two reads, it touched nothing (LittleBigPlanet at 25-30 fps took
 * several taps to start). A release waits until the game has read the contact once and it has lasted TOUCH_MIN_US, a short
 * real tap's length; window_touch_contacts lifts it then, after reporting it */
#define TOUCH_MIN_US 60000
typedef struct { volatile int read, up; volatile uint64_t t0; } TouchHold;
static TouchHold hold_mouse[2], hold_tp[TP_FINGERS], hold_st[ST_FINGERS];   /* hold_mouse: the left button's front contact, the right's rear */
static uint64_t now_us(void);
static void hold_down(TouchHold *h) { h->read = 0; h->up = 0; h->t0 = now_us(); }
static int hold_release(TouchHold *h) { if (h->read && now_us() - h->t0 >= TOUCH_MIN_US) { h->up = 0; return 1; } h->up = 1; return 0; }   /* 1: lift it now */
static int hold_due(TouchHold *h) { h->read = 1; if (h->up && now_us() - h->t0 >= TOUCH_MIN_US) { h->up = 0; return 1; } return 0; }   /* a read reported it: 1 when its release is due */
static volatile int cur_mode;              /* 0 off, 1 front (LB held), 2 rear (RB held) */
static volatile int cur_down, cur_x[2] = {960, 960}, cur_y[2] = {544, (REAR_Y0 + REAR_Y1) / 2};
/* Two cursors (two-finger gestures -- Killzone's valves): while a bumper is held, once BOTH sticks have moved the cursor
 * splits in two -- the left stick keeps the first, the right stick steers a second that starts where the first was -- and
 * the press (Cross, L2 or R2) puts both down. Until then either stick moves the one cursor, as before, so one-finger use
 * (menus, drawing) never grows a stray second touch. Reset when the bumper is let go. */
static volatile int cur2_on, cur2_x[2], cur2_y[2];
static int cur_used_l, cur_used_r;
static int cur_cross, cur_trig[2];   /* what holds the cursor touch down: Cross, L2, R2 (cur_down = any of them) */
static int trig_touch[2];            /* this trigger pressed a cursor touch: no L/R to the game until it is let go */
static volatile int mouse_rear_down, mouse_rear_x, mouse_rear_y;
static int lb_held, rb_held, ltrig_on, rtrig_on;   /* the pair that holds the touch cursor; the pair that is L and R (pad_second, pad_main) */
static int ptrig[2];                                /* the physical triggers past their press point (hysteresis) */
/* "shoulder_buttons" (shared): "triggers", the default: the triggers are the game's L and R and the bumpers the other pair
 * (the touch cursor; a PS TV's L2/R2); "bumpers": the other way round, as a PS TV's own pad has it. Read with the bindings
 * (kb_reload: at start and as the menu closes, when nothing is held) */
static int shoulders_swapped;
static volatile int pad_gyro;               /* the pad has a gyroscope and accelerometer streaming (motion.c) */
static int pad_aim_sensor;
void motion_feed_accel(const float s[3], uint64_t t_ns); void motion_feed_gyro(const float s[3], uint64_t t_ns);
void motion_recenter(void); void motion_pause(void); void motion_lost(void); void motion_feed_virtual(float angle, uint64_t t_ns); int motion_use_virtual(int on, float *roll);
int window_gyro_present(void) { return pad_gyro; }
static SDL_Window *win;
extern SDL_DisplayID mosaic_initial_display(SDL_DisplayID point);
extern void mosaic_apply_display(SDL_Window *window, SDL_DisplayID startup);

typedef struct {
    uint64_t until;
    CodBodRumbleEvent event;
} CodBodRumbleState;
static unsigned codbod_rumble_pending;
static int codbod_rumble_enabled;
static int codbod_rumble_trace;
static uint32_t codbod_menu_direction_buttons;
static uint32_t codbod_menu_claimed_mouse;
static int codbod_cutscene_cross, codbod_cutscene_meter;
static uint64_t codbod_intro_seen, codbod_intro_skip, codbod_movie_skip_owner;
uint64_t codbod_movie_owner(void);

void window_codbod_intro_seen(void) {
    __atomic_store_n(&codbod_intro_seen, SDL_GetTicks(), __ATOMIC_RELEASE);
}

int window_codbod_take_intro_skip(void) {
    const uint64_t until = __atomic_exchange_n(&codbod_intro_skip, 0, __ATOMIC_ACQ_REL);
    return until && SDL_GetTicks() <= until;
}

int window_codbod_cutscene_progress(void) {
    return __atomic_load_n(&codbod_cutscene_meter, __ATOMIC_ACQUIRE) - 1;
}
static int codbod_menu_tab_shortcut(void);

static void codbod_menu_direction_tick(SDL_Gamepad *pad, int enabled) {
    uint32_t result = 0;
    if (enabled) {
        const bool *keys = SDL_GetKeyboardState(NULL);
        static const struct { SDL_Scancode key; SDL_GamepadButton pad; uint32_t bit; } directions[] = {
            { SDL_SCANCODE_UP, SDL_GAMEPAD_BUTTON_DPAD_UP, UP },
            { SDL_SCANCODE_DOWN, SDL_GAMEPAD_BUTTON_DPAD_DOWN, DOWN },
            { SDL_SCANCODE_LEFT, SDL_GAMEPAD_BUTTON_DPAD_LEFT, LEFT },
            { SDL_SCANCODE_RIGHT, SDL_GAMEPAD_BUTTON_DPAD_RIGHT, RIGHT },
        };
        for (unsigned i = 0; i < sizeof directions / sizeof directions[0]; i++) {
            if (keys[directions[i].key] || (pad && SDL_GetGamepadButton(pad, directions[i].pad)))
                result |= directions[i].bit;
        }
        if (keys[SDL_SCANCODE_TAB] && codbod_menu_tab_shortcut() && codbod_menu_has_prompt(PBA_TRIANGLE))
            result |= TRIANGLE;
    }
    __atomic_store_n(&codbod_menu_direction_buttons, result, __ATOMIC_RELAXED);
}

static pthread_mutex_t codbod_gyro_lock = PTHREAD_MUTEX_INITIALIZER;
static int codbod_gyro_aiming;
static uint64_t codbod_gyro_timestamp;
static float codbod_gyro_yaw, codbod_gyro_pitch;

static void codbod_gyro_gate(int aiming) {
    if (aiming == __atomic_load_n(&codbod_gyro_aiming, __ATOMIC_RELAXED)) return;
    pthread_mutex_lock(&codbod_gyro_lock);
    __atomic_store_n(&codbod_gyro_aiming, aiming, __ATOMIC_RELEASE);
    codbod_gyro_timestamp = 0;
    codbod_gyro_yaw = codbod_gyro_pitch = 0;
    pthread_mutex_unlock(&codbod_gyro_lock);
}

static float codbod_gyro_rate(float rate) {
    const float deadzone = 0.022f;
    return isfinite(rate) ? copysignf(fmaxf(fabsf(rate) - deadzone, 0), rate) : 0;
}

static void codbod_gyro_sample(const SDL_GamepadSensorEvent *event) {
    if (!__atomic_load_n(&codbod_gyro_aiming, __ATOMIC_RELAXED)) return;
    const uint64_t stamp = event->sensor_timestamp ? event->sensor_timestamp : event->timestamp;
    const uint64_t prior = codbod_gyro_timestamp;
    codbod_gyro_timestamp = stamp;
    if (!prior || stamp <= prior || stamp - prior > 50000000) return;
    const float degrees = (float)(stamp - prior) * 1e-9f * (180.f / (float)M_PI) *
        (float)settings_float("gyro_sens", 1);
    pthread_mutex_lock(&codbod_gyro_lock);
    codbod_gyro_yaw = fmaxf(-30, fminf(30, codbod_gyro_yaw + codbod_gyro_rate(event->data[1]) * degrees));
    codbod_gyro_pitch = fmaxf(-30, fminf(30, codbod_gyro_pitch + codbod_gyro_rate(event->data[0]) * degrees));
    pthread_mutex_unlock(&codbod_gyro_lock);
}

void window_take_codbod_gyro_aim(float *yaw, float *pitch) {
    *yaw = *pitch = 0;
    if (!__atomic_load_n(&codbod_gyro_aiming, __ATOMIC_ACQUIRE)) return;
    pthread_mutex_lock(&codbod_gyro_lock);
    *yaw = codbod_gyro_yaw;
    *pitch = codbod_gyro_pitch;
    codbod_gyro_yaw = codbod_gyro_pitch = 0;
    pthread_mutex_unlock(&codbod_gyro_lock);
}

int codbod_rumble_listening(void) {
    return codbod_rumble_trace || __atomic_load_n(&codbod_rumble_enabled, __ATOMIC_RELAXED);
}

void codbod_rumble_signal(CodBodRumbleEvent event) {
    if (!codbod_rumble_listening()) return;
    if (codbod_rumble_trace) {
        static const char *const names[] = {
            [CODBOD_RUMBLE_SHOT] = "shot", [CODBOD_RUMBLE_FLASH_THROW] = "flash-throw",
            [CODBOD_RUMBLE_GRENADE_THROW] = "grenade-throw", [CODBOD_RUMBLE_EQUIPMENT] = "equipment",
            [CODBOD_RUMBLE_NVG] = "night-vision", [CODBOD_RUMBLE_RELOAD] = "reload",
            [CODBOD_RUMBLE_KNIFE_SWING] = "knife-swing", [CODBOD_RUMBLE_HIT] = "hit",
            [CODBOD_RUMBLE_KNIFE_HIT] = "knife-hit", [CODBOD_RUMBLE_BLAST_SOFT] = "blast-soft",
            [CODBOD_RUMBLE_FLASH_BLAST] = "flash-blast", [CODBOD_RUMBLE_BLAST] = "blast",
		    [CODBOD_RUMBLE_BREACH] = "breach", [CODBOD_RUMBLE_DEATH] = "death", [CODBOD_RUMBLE_DEFEAT] = "defeat",
        };
        fprintf(stderr, "codbod rumble event: %s\n", names[event]);
    }
    __atomic_fetch_or(&codbod_rumble_pending, 1u << event, __ATOMIC_RELAXED);
}

static void codbod_rumble_stop(SDL_Gamepad *pad, CodBodRumbleState *state) {
    if (pad && state->until) SDL_RumbleGamepad(pad, 0, 0, 0);
    state->until = 0;
}

static void codbod_rumble_tick(SDL_Gamepad *pad, int enabled, int in_menu, CodBodRumbleState *state) {
    const int gain = settings_int("codbod_gamepad_rumble_strength", 85);
    const int strength = gain < 0 ? 0 : gain > 100 ? 100 : gain;
    enabled = enabled && pad && strength && settings_int("codbod_gamepad_rumble", 1) &&
        SDL_GetBooleanProperty(SDL_GetGamepadProperties(pad), SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN, false);
    __atomic_store_n(&codbod_rumble_enabled, enabled, __ATOMIC_RELAXED);
    unsigned pending = __atomic_exchange_n(&codbod_rumble_pending, 0, __ATOMIC_RELAXED);
    const unsigned terminal = (1u << CODBOD_RUMBLE_DEATH) | (1u << CODBOD_RUMBLE_DEFEAT);
    if (pending && codbod_rumble_trace)
        fprintf(stderr, "rumble mixer: bits=%x enabled=%d menu=%d gain=%d\n", pending,enabled,in_menu,strength);
    if (in_menu) pending &= terminal;
    if (!enabled || (in_menu && !pending && state->event < CODBOD_RUMBLE_DEATH)) {
        codbod_rumble_stop(pad, state);
        return;
    }
    const uint64_t now = SDL_GetTicks();
    if (now >= state->until) state->until = 0;
    if (!pending) return;

    int event = CODBOD_RUMBLE_COUNT - 1;
    while (!(pending & (1u << event))) --event;
    const int same_impact = event == (int)state->event && event >= CODBOD_RUMBLE_FLASH_BLAST;
    if (state->until && (event < (int)state->event || state->event >= CODBOD_RUMBLE_DEATH || same_impact)) return;

    static const struct { unsigned low, high, ms; } effect[] = {
        [CODBOD_RUMBLE_SHOT] = { 19800, 22800, 82 },
        [CODBOD_RUMBLE_GRENADE_THROW] = { 20500, 22800, 112 },
        [CODBOD_RUMBLE_FLASH_THROW] = { 20000, 22800, 112 },
        [CODBOD_RUMBLE_EQUIPMENT] = { 19300, 22500, 105 },
        [CODBOD_RUMBLE_NVG] = { 18200, 21600, 100 },
        [CODBOD_RUMBLE_KNIFE_SWING] = { 16000, 22000, 80 },
        [CODBOD_RUMBLE_BLAST_SOFT] = { 17500, 15500, 95 },
        [CODBOD_RUMBLE_HIT] = { 30000, 35000, 110 },
        [CODBOD_RUMBLE_RELOAD] = { 37200, 42500, 166 },
        [CODBOD_RUMBLE_KNIFE_HIT] = { 34000, 38500, 125 },
        [CODBOD_RUMBLE_FLASH_BLAST] = { 37000, 44000, 175 },
        [CODBOD_RUMBLE_BLAST] = { 42500, 36000, 185 },
        [CODBOD_RUMBLE_BREACH] = { 62500, 60000, 200 },
        [CODBOD_RUMBLE_DEATH] = { UINT16_MAX, 64000, 390 },
        [CODBOD_RUMBLE_DEFEAT] = { 62000, 60000, 330 },
    };
    if (SDL_RumbleGamepad(pad, effect[event].low * strength / 100,
                         effect[event].high * strength / 100, effect[event].ms)) {
        state->until = now + effect[event].ms;
        state->event = (CodBodRumbleEvent)event;
        if (codbod_rumble_trace)
            fprintf(stderr, "rumble sent: id=%d low=%u high=%u ms=%u\n",event,
                effect[event].low*strength/100,effect[event].high*strength/100,effect[event].ms);
    } else {
        static int reported;
        if (!reported || codbod_rumble_trace) fprintf(stderr, "rumble rejected: %s\n", SDL_GetError());
        reported = 1;
    }
}

/* ---- keyboard + mouse (settings "input_mode": auto | pad | kbm, default auto; "mouse_look" 1, "mouse_sens"
 * 1.0, "mouse_invert" 0, "bind_<action>" an SDL key name). auto: the scheme follows the device last used --
 * a bound key switches to keyboard+mouse, a pad button or stick back to the pad. With keyboard+mouse on
 * (and the menu closed, the window focused, Alt not held) the mouse is captured: its motion is the look,
 * the left button R (fire), the right L (aim); holding Alt frees the cursor, which is then the touch panel
 * as before (left button front, right rear). The keys are a PC layout by default (WASD the left stick,
 * Space Cross, ...), every one rebindable on the menu's Controls page.
 * The look: a game with a raw-look hook (hooks.c, e.g. uc_mouse_look) takes the motion each game frame
 * through window_mouse_delta and turns it into its camera directly, no stick curve in between; with no
 * such hook taking it (none for the game, or not in play) the motion is a right-stick stand-in instead.
 * The window thread writes, game threads read: the motion is two fixed-point accumulators, exchanged. */
/* Motion alone can come from the touchpad, window focus or a bumped mouse.
 * Haptics follow deliberate input independently of cursor presentation. */
static int codbod_pad_haptics;
static int kbm_auto;                       /* auto mode's current choice: 1 keyboard+mouse, 0 pad */
static char kbm_why[48];                   /* what made that choice last (logged as the scheme changes) */
static int kbm_on;

static SDL_Keycode overlay_menu_key = SDLK_F10;
static SDL_Scancode overlay_menu_scan;
static int overlay_pad_button = SDL_GAMEPAD_BUTTON_GUIDE, overlay_raw_button = -1;
static int overlay_trigger_down;
void window_reload_shortcut(void) {
    const int previous_button = overlay_pad_button;
    char key[96], value[96], mode[24];
    const int custom = !strcmp(settings_str("padbind_cascade_device","standard",mode,sizeof mode),"custom")
        && !strcmp(settings_str("input_mode","auto",mode,sizeof mode),"pad");
    overlay_menu_key = SDL_GetKeyFromName(settings_str(cascade_overlay_keys[0],"F10",key,sizeof key));
    if (!overlay_menu_key) overlay_menu_key = SDLK_F10;
    overlay_menu_scan = SDL_GetScancodeFromKey(overlay_menu_key,NULL);
    settings_str(cascade_overlay_keys[custom ? 2 : 1],"guide",value,sizeof value);
    overlay_raw_button = custom && !strncmp(value,"button",6) ? atoi(value+6) : -1;
    overlay_pad_button = pb_input_parse(value);
    if (overlay_pad_button < 0) overlay_pad_button = SDL_GetGamepadButtonFromString(value);
    if (overlay_pad_button < 0 && overlay_raw_button < 0) overlay_pad_button = SDL_GAMEPAD_BUTTON_GUIDE;
    if (previous_button != overlay_pad_button) overlay_trigger_down = 0;
}
const char *window_overlay_key_label(void) { return SDL_GetKeyName(overlay_menu_key); }
int window_kbm_active(void) { return __atomic_load_n(&kbm_on, __ATOMIC_ACQUIRE); }
static volatile int rel_on;
static int mouse_look_active;
static uint64_t rel_since_us;              /* when the capture last began (rel_on) */        /* keyboard+mouse in use; the mouse captured (looking) */
static int mouse_dx_q8, mouse_dy_q8;       /* motion since a raw-look hook last took it, x256 (atomics) */
static int look_dx_q8, look_dy_q8;         /* the same motion, for the right-stick stand-in (this thread) */
static volatile uint64_t raw_taken_us;     /* when a raw-look hook last took the motion */
static int kbm_lmb, kbm_rmb;               /* captured mouse buttons held (R, L) */
static int mouse_fire_button = SDL_BUTTON_LEFT, mouse_aim_button = SDL_BUTTON_RIGHT;

/* Average mouse counts before clipping to the emulated stick's range.
 * A time constant near a game frame bridges empty SDL polls between events. */
static float paced_mouse_axis(float previous, float counts, float dt, float sensitivity, float time_constant, int clip) {
	if (dt <= 0) return previous;
	const float decay = -expm1f(-dt / time_constant);
	const float rate = counts * sensitivity / (900.0f * dt);
	/* A deliberate change of direction should not carry the old turn. */
	if (rate * previous < 0) previous = 0;
	const float next = previous + (rate - previous) * decay;
	return clip ? fmaxf(-1.0f, fminf(1.0f, next)) : next;
}

/* The guest's turn rate rises sharply with stick deflection. Give short
 * mouse movements more travel, and taper compensation to zero on release. */
static float precision_mouse_magnitude(float motion, float deadzone) {
	const float m = fminf(motion, 1.0f);
	const float response = m * (1.0f + 0.60f * (1.0f - m));
	const float compensation = deadzone * fminf(1.0f, m / 0.015f);
	return compensation + (1.0f - deadzone) * response;
}

static float precision_mouse_component(float motion, float deadzone) {
	return copysignf(precision_mouse_magnitude(fabsf(motion), deadzone), motion);
}

/* Invert the measured hip-fire yaw curve over its monotone range. These
 * knots are late-window estimates in degrees per guest update, not ADS gains. */
static float calibrated_mouse_component(float motion, float deadzone, int micro_look) {
	static const float rate[] = {0, .113f, .468f, .733f, 1.242f, 3.014f, 7.294f};
	static const float tilt[] = {0, .189f, .252f, .314f, .409f, .567f, .756f};
	const float target = fabsf(motion) * rate[6];
	if (target == 0) return 0;
	if (micro_look && target < rate[2]) {
		/* Move the first useful guest byte down the curve. Keep a small
		 * neutral region and rejoin the measured curve at stick byte 160. */
		const float floor = .002f * rate[6];
		const float first = .065f;
		const float tilt_value = target <= first
			? tilt[1] * fmaxf(0, (target - floor) / (first - floor))
			: tilt[1] + (tilt[2] - tilt[1]) * (target - first) / (rate[2] - first);
		const float adjustment = (deadzone - .22f) * fminf(1, target / rate[1]);
		return copysignf(fminf(1, fmaxf(0, tilt_value + adjustment)), motion);
	}
	size_t k = 1;
	while (k < 6 && target > rate[k]) ++k;
	const float fraction = fminf(1, (target - rate[k - 1]) / (rate[k] - rate[k - 1]));
	const float calibrated = tilt[k - 1] + fraction * (tilt[k] - tilt[k - 1]);
	/* A user-provided dead-zone adjustment remains available. */
	const float adjustment = (deadzone - .22f) * fminf(1, target / rate[1]);
	return copysignf(fminf(1, fmaxf(0, calibrated + adjustment)), motion);
}

static void paced_look_step(float velocity[2], float dx, float dy, float dt,
	float sensitivity, int invert, int mode) {
	const float tau = mode >= 2 ? 0.014f : 0.022f;
	velocity[0] = paced_mouse_axis(velocity[0], dx, dt, sensitivity, tau, mode < 6);
	velocity[1] = paced_mouse_axis(velocity[1], dy, dt, invert ? -sensitivity : sensitivity, tau, mode < 6);
}

static void legacy_look_step(float velocity[2], float dx, float dy, float dt, float sensitivity, int invert) {
	const float gain = dt > 0 ? sensitivity / 900.0f / dt : 0;
	const float blend = dt > 0 ? fminf(1, dt / .008f) : 1;
	const float x = fminf(1, fmaxf(-1, dx * gain));
	const float y = fminf(1, fmaxf(-1, dy * gain * (invert ? -1 : 1)));
	velocity[0] += (x - velocity[0]) * blend;
	velocity[1] += (y - velocity[1]) * blend;
}

static void frame_look_step(float velocity[2], float dx, float dy, float dt, float sensitivity, int invert) {
	const float gain = dt > 0 ? sensitivity / (900.0f * dt) : 0;
	velocity[0] = dx * gain;
	velocity[1] = dy * gain * (invert ? -1 : 1);
}

static float calibrated_look_scale(float magnitude) {
	const float knee = .65f;
	const float headroom = 1.0f - knee;
	if (magnitude <= knee) return 1.0f;
	const float excess = magnitude - knee;
	return (knee + headroom * excess / (headroom + excess)) / magnitude;
}

static void paced_look_bytes(const float velocity[2], int mode, float dz, uint8_t out[2]) {
	const float x = velocity[0], y = velocity[1], mag = hypotf(x, y);
	float ox = 0, oy = 0;
	if (mag > 0.002f) {
		if (mode >= 5) {
			const float scale = mode >= 6 ? calibrated_look_scale(mag) : 1.0f;
			ox = calibrated_mouse_component(x * scale, dz, mode >= 7);
			oy = calibrated_mouse_component(y * scale, dz, mode >= 7);
		} else if (mode == 4) {
			ox = precision_mouse_component(x, dz);
			oy = precision_mouse_component(y, dz);
		} else {
			const float scaled = mode == 3 ? precision_mouse_magnitude(mag, dz) : fminf(1.0f, dz + mag * (1 - dz));
			ox = x * scaled / mag;
			oy = y * scaled / mag;
		}
	}
	out[0] = (uint8_t)lroundf(127.5f + ox * 127.5f);
	out[1] = (uint8_t)lroundf(127.5f + oy * 127.5f);
}
/* Tilt (motion.c's virtual pad): Uncharted's balance beams and river slide are steered by tilting the Vita, and
 * keyboard and mouse have no gyro. In a tilt section (window_tilt_tick: the section's per-frame update, hooked in
 * hooks.c) movement is restricted, so the move-left/right keys (A / D) tilt -- easing to a full tilt while held,
 * back to level on release -- and a pad without a gyro tilts with its left stick; that stick's left/right is held
 * back from the game there (window_input). The mouse stays the look. A gyro pad in hand tilts itself. */
static volatile uint64_t tilt_tick_ns;     /* the game's last tilt-section tick (window_tilt_tick, any thread; SDL_GetTicksNS) */
static int tilt_section;                   /* in a tilt section: a tick within the last 0.25 s (this thread, each frame) */
static volatile int tilt_kind;             /* what the section is (window_tilt_tick): 1 a balance beam, 2 a slide -- the toast's wording */
static float tilt;                         /* radians, positive = the right side down */
#define TILT_MAX 0.70f                     /* ~40 degrees either way */
/* the game is in a tilt section this frame (a hook on the section's per-frame update, hooks.c): the section lasts
 * while these keep coming and lapses 0.25 s after the last (a paused game stops them too) */
void window_tilt_tick(int kind) { tilt_kind = kind; __atomic_store_n(&tilt_tick_ns, SDL_GetTicksNS(), __ATOMIC_RELAXED); }
enum { KB_MOVE_UP, KB_MOVE_DOWN, KB_MOVE_LEFT, KB_MOVE_RIGHT };   /* the first four bindings: the left stick */
typedef struct { const char *key, *label, *def; uint32_t bit; SDL_Keycode kc; int held; } KbBind;
static KbBind kb_binds[] = {
	{"bind_move_up", "Move forward (left stick)", "W", 0}, {"bind_move_down", "Move back", "S", 0},
	{"bind_move_left", "Move left", "A", 0}, {"bind_move_right", "Move right", "D", 0},
	{"bind_cross", "Cross", "Space", CROSS}, {"bind_circle", "Circle", "C", CIRCLE},
	{"bind_square", "Square", "F", SQUARE}, {"bind_triangle", "Triangle", "E", TRIANGLE},
	{"bind_l", "L (also the right mouse button)", "Q", LTRIG}, {"bind_r", "R (also the left mouse button)", "R", RTRIG},
	{"bind_start", "Start", "Return", START}, {"bind_select", "Select", "Tab", SELECT},
	{"bind_up", "D-pad up", "Up", UP}, {"bind_down", "D-pad down", "Down", DOWN},
	{"bind_left", "D-pad left", "Left", LEFT}, {"bind_right", "D-pad right", "Right", RIGHT},
	{"bind_sprint", "Sprint (hold)", "Left Shift", 0},
};
enum { KB_N = (int)(sizeof kb_binds / sizeof kb_binds[0]), KB_SPRINT = KB_N - 1, KB_CROSS = 4, KB_SQUARE = 6 };
static int sprint_state = -1;
static uint32_t cascade_square, cascade_prone_button;
static uint64_t cascade_posture_sample;
void window_codbod_posture(unsigned state) {
    __atomic_store_n(&cascade_posture_sample,(now_us()<<8)|(state<8?state:255),__ATOMIC_RELEASE);
}
static uint32_t codbod_wheel_button;
int window_kbm_sprint_state(void) { return __atomic_load_n(&sprint_state, __ATOMIC_RELAXED); }
static void tilt_section_update(void) {
	uint64_t t = __atomic_load_n(&tilt_tick_ns, __ATOMIC_RELAXED);
	int on = t && SDL_GetTicksNS() - t < 250000000ull;
	if (on && !tilt_section) {   /* what tilts, as a badge (overlay.cpp) */
		const char *title = tilt_kind == 2 ? "Slide" : "Balance", *verb = tilt_kind == 2 ? "steer" : "tilt";
		char msg[160];
		if (window_kbm_active()) snprintf(msg, sizeof msg, "[%s] [%s] %s left / right", SDL_GetKeyName(kb_binds[KB_MOVE_LEFT].kc), SDL_GetKeyName(kb_binds[KB_MOVE_RIGHT].kc), verb);
		else if (!pad_gyro) snprintf(msg, sizeof msg, "Left stick: %s left / right", verb);
		else snprintf(msg, sizeof msg, "Tilt the controller to %s", verb);
		overlay_toast_titled(title, msg, 5.0);
	}
	tilt_section = on;
}
/* the controller's bindings (ui/padbind.h), read with the keyboard's in kb_reload */
static PadBinds pbind; static int pb_loaded;
static uint64_t prompt_keys[PBA_N];
static uint64_t prompt_movement[4];
static int prompt_pad_bindings[PBA_N];
static int prompt_pad_type;
// Both overlay and skip use the same published layout, including manual overrides.
int window_prompt_family(void) {
    const int type = __atomic_load_n(&prompt_pad_type, __ATOMIC_ACQUIRE);
    if (type == SDL_GAMEPAD_TYPE_PS3 || type == SDL_GAMEPAD_TYPE_PS4 || type == SDL_GAMEPAD_TYPE_PS5) return 1;
    if (type >= SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO && type <= SDL_GAMEPAD_TYPE_GAMECUBE) return 3;
    return type == SDL_GAMEPAD_TYPE_UNKNOWN ? 0 : 2;
}
static const char *prompt_key_name(SDL_Keycode key) {
	static const struct { SDL_Keycode code; const char *label; } short_names[] = {
		{SDLK_SPACE, "SPACE"}, {SDLK_ESCAPE, "ESC"}, {SDLK_RETURN, "ENT"}, {SDLK_BACKSPACE, "BKSP"},
		{SDLK_LCTRL, "LCTRL"}, {SDLK_RCTRL, "RCTRL"}, {SDLK_LSHIFT, "LSHFT"}, {SDLK_RSHIFT, "RSHFT"},
		{SDLK_LALT, "LALT"}, {SDLK_RALT, "RALT"}, {SDLK_LGUI, "LWIN"}, {SDLK_RGUI, "RWIN"},
		{SDLK_APPLICATION, "MENU"}, {SDLK_CAPSLOCK, "CAPS"}, {SDLK_INSERT, "INS"}, {SDLK_DELETE, "DEL"},
		{SDLK_PAGEUP, "PGUP"}, {SDLK_PAGEDOWN, "PGDN"}, {SDLK_PRINTSCREEN, "PRTSC"}, {SDLK_SCROLLLOCK, "SCRLK"},
		{SDLK_NUMLOCKCLEAR, "NUM"}, {SDLK_KP_ENTER, "NENT"}, {SDLK_KP_PLUS, "N+"}, {SDLK_KP_MINUS, "N-"},
		{SDLK_KP_DIVIDE, "N/"}, {SDLK_KP_MULTIPLY, "N*"}, {SDLK_KP_EQUALS, "N="}, {SDLK_KP_PERIOD, "N."},
		{SDLK_KP_COMMA, "N,"}, {SDLK_KP_00, "N00"}, {SDLK_KP_000, "N000"},
		{SDLK_VOLUMEUP, "VOL+"}, {SDLK_VOLUMEDOWN, "VOL-"}, {SDLK_MUTE, "MUTE"},
		{SDLK_MEDIA_PLAY, "PLAY"}, {SDLK_MEDIA_PAUSE, "PAUSE"}, {SDLK_MEDIA_PLAY_PAUSE, "PLAY/II"},
		{SDLK_MEDIA_STOP, "STOP"}, {SDLK_MEDIA_NEXT_TRACK, "NEXT"}, {SDLK_MEDIA_PREVIOUS_TRACK, "PREV"},
		{SDLK_MEDIA_REWIND, "<<"}, {SDLK_MEDIA_FAST_FORWARD, ">>"}, {SDLK_MEDIA_SELECT, "MEDIA"},
		{SDLK_MEDIA_RECORD, "REC"}, {SDLK_MEDIA_EJECT, "EJECT"},
		{SDLK_CHANNEL_INCREMENT, "CH+"}, {SDLK_CHANNEL_DECREMENT, "CH-"},
		{SDLK_AC_BACK, "BACK"}, {SDLK_AC_FORWARD, "FWD"}, {SDLK_AC_HOME, "HOME"}, {SDLK_AC_REFRESH, "RFRSH"},
		{SDLK_AC_SEARCH, "FIND"}, {SDLK_AC_BOOKMARKS, "MARKS"}, {SDLK_AC_STOP, "STOP"},
		{SDLK_AC_NEW, "NEW"}, {SDLK_AC_OPEN, "OPEN"}, {SDLK_AC_CLOSE, "CLOSE"}, {SDLK_AC_EXIT, "EXIT"},
		{SDLK_AC_SAVE, "SAVE"}, {SDLK_AC_PRINT, "PRINT"}, {SDLK_AC_PROPERTIES, "PROPS"},
	};
	static const char *const numpad[] = {"N1", "N2", "N3", "N4", "N5", "N6", "N7", "N8", "N9", "N0"};
	if (key >= SDLK_KP_1 && key <= SDLK_KP_0) return numpad[key - SDLK_KP_1];
	for (unsigned i = 0; i < sizeof short_names / sizeof short_names[0]; i++)
		if (short_names[i].code == key) return short_names[i].label;
	return SDL_GetKeyName(key);
}
static uint64_t prompt_key_cap(SDL_Keycode key) {
	const char *name = prompt_key_name(key);
	uint64_t cap = 0;
	if (key != SDLK_UNKNOWN && name && *name && strlen(name) <= 7) {
		cap = PROMPT_KEY;
		for (unsigned j = 0; name[j]; j++) {
			unsigned char c = (unsigned char)name[j];
			if (c < 32 || c > 126) { cap = 0; break; }
			if (c >= 'a' && c <= 'z') c -= 'a' - 'A';
			cap |= (uint64_t)c << (8 * (j + 1));
		}
	}
	if (key == SDLK_UP) cap = PROMPT_ARROW_UP;
	if (key == SDLK_DOWN) cap = PROMPT_ARROW_DOWN;
	if (key == SDLK_LEFT) cap = PROMPT_ARROW_LEFT;
	if (key == SDLK_RIGHT) cap = PROMPT_ARROW_RIGHT;
	return cap;
}

static void publish_prompt_bindings(void) {
	static const int move[]={KB_MOVE_LEFT,KB_MOVE_RIGHT,KB_MOVE_UP,KB_MOVE_DOWN};
	for (int i=0;i<4;i++)
		__atomic_store_n(&prompt_movement[i],prompt_key_cap(kb_binds[move[i]].kc),__ATOMIC_RELEASE);
	for (int a = 0; a < PBA_N; a++) {
		__atomic_store_n(&prompt_pad_bindings[a], pbind.in[a], __ATOMIC_RELAXED);
		const int key_index = KB_MOVE_RIGHT + 1 + a;
		if (key_index >= KB_SPRINT) continue;
		const SDL_Keycode key = kb_binds[key_index].kc;
		const uint64_t cap = prompt_key_cap(key);
		__atomic_store_n(&prompt_keys[a], cap, __ATOMIC_RELEASE);
	}
}

/* Renderer reads a copy of the active window's bindings without querying an SDL key name off the UI thread. */
static PromptIcon prompt_icon_from_cap(uint64_t cap) {
	PromptIcon icon = { .style = (uint8_t)cap };
	for (unsigned j = 0; j < 7; j++) icon.label[j] = (char)(cap >> (8 * (j + 1)));
	return icon;
}

static PromptIcon prompt_pad_icon(int in, int a, int full) {
	PromptIcon icon = {0};
	const SDL_GamepadType type = __atomic_load_n(&prompt_pad_type, __ATOMIC_ACQUIRE);
	if (type == SDL_GAMEPAD_TYPE_UNKNOWN) return icon;
	const int ps = type == SDL_GAMEPAD_TYPE_PS3 || type == SDL_GAMEPAD_TYPE_PS4 || type == SDL_GAMEPAD_TYPE_PS5;
	const int sw = type >= SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO && type <= SDL_GAMEPAD_TYPE_GAMECUBE;
	if (in >= SDL_GAMEPAD_BUTTON_SOUTH && in <= SDL_GAMEPAD_BUTTON_NORTH) {
		static const uint8_t marks[] = {PROMPT_PS_CROSS, PROMPT_PS_CIRCLE, PROMPT_PS_SQUARE, PROMPT_PS_TRIANGLE};
		if (ps) {
			if (full || a != in) icon.style = marks[in];
			return icon;
		}
		const int label = SDL_GetGamepadButtonLabelForType(type, in);
		if (label >= SDL_GAMEPAD_BUTTON_LABEL_A && label <= SDL_GAMEPAD_BUTTON_LABEL_Y) {
			icon.style = PROMPT_FACE;
			icon.label[0] = "ABXY"[label - SDL_GAMEPAD_BUTTON_LABEL_A];
		}
		return icon;
	}
	if (in >= SDL_GAMEPAD_BUTTON_DPAD_UP && in <= SDL_GAMEPAD_BUTTON_DPAD_RIGHT) {
		static const uint8_t arrows[] = {PROMPT_ARROW_UP, PROMPT_ARROW_DOWN, PROMPT_ARROW_LEFT, PROMPT_ARROW_RIGHT};
		if (full || a != PBA_UP + in - SDL_GAMEPAD_BUTTON_DPAD_UP) icon.style = arrows[in - SDL_GAMEPAD_BUTTON_DPAD_UP];
		return icon;
	}
	const char *label = NULL;
	switch (in) {
	case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER: label = sw ? "L" : ps ? "L1" : "LB"; break;
	case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER: label = sw ? "R" : ps ? "R1" : "RB"; break;
	case PBI_LTRIG: label = sw ? "ZL" : ps ? "L2" : "LT"; break;
	case PBI_RTRIG: label = sw ? "ZR" : ps ? "R2" : "RT"; break;
	case SDL_GAMEPAD_BUTTON_BACK:
		if (!sw && !ps) return (PromptIcon){ .style = PROMPT_PAD_VIEW };
		label = sw ? "-" : "SHARE";
		break;
	case SDL_GAMEPAD_BUTTON_START:
		if (!sw && !ps) return (PromptIcon){ .style = PROMPT_PAD_MENU };
		label = sw ? "+" : "START";
		break;
	case SDL_GAMEPAD_BUTTON_LEFT_STICK: return (PromptIcon){ .style = PROMPT_STICK, .label = "L3" };
	case SDL_GAMEPAD_BUTTON_RIGHT_STICK: return (PromptIcon){ .style = PROMPT_STICK, .label = "R3" };
	case SDL_GAMEPAD_BUTTON_MISC1: return (PromptIcon){ .style = PROMPT_PAD_CAPTURE };
	case SDL_GAMEPAD_BUTTON_TOUCHPAD: return (PromptIcon){ .style = PROMPT_PAD_TOUCH };
	default: break;
	}
	if (label) { icon.style = PROMPT_SHOULDER; snprintf(icon.label, sizeof icon.label, "%s", label); }
	return icon;
}

static PromptIcon prompt_icon_for_action(int a, int mouse_look, int full) {
	if (a < 0 || a >= PBA_N) return (PromptIcon){0};
	if (window_kbm_active()) {
		if (mouse_look && (a == PBA_L || a == PBA_R)) {
			const int button = a == PBA_L ? __atomic_load_n(&mouse_aim_button, __ATOMIC_RELAXED) :
			                               __atomic_load_n(&mouse_fire_button, __ATOMIC_RELAXED);
			if (button == SDL_BUTTON_LEFT) return (PromptIcon){ .style = PROMPT_MOUSE_LEFT };
			if (button == SDL_BUTTON_MIDDLE) return (PromptIcon){ .style = PROMPT_MOUSE_MIDDLE };
			if (button == SDL_BUTTON_RIGHT) return (PromptIcon){ .style = PROMPT_MOUSE_RIGHT };
			if (button == SDL_BUTTON_X1) return (PromptIcon){ .style = PROMPT_MOUSE_X1 };
			if (button == SDL_BUTTON_X2) return (PromptIcon){ .style = PROMPT_MOUSE_X2 };
		}
		return prompt_icon_from_cap(__atomic_load_n(&prompt_keys[a], __ATOMIC_ACQUIRE));
	}
	return prompt_pad_icon(__atomic_load_n(&prompt_pad_bindings[a], __ATOMIC_RELAXED), a, full);
}

PromptIcon window_prompt_icon(int a, int mouse_look) {
	return prompt_icon_for_action(a, mouse_look, 0);
}

PromptIcon window_codbod_prompt_icon(int a, int mouse_look) {
	return prompt_icon_for_action(a, mouse_look, 1);
}

static void cascade_reload(void);
static void cascade_collect(int port,int *keys,int *xs,int *ys,int max,int *n);
static int cascade_custom;
static int cascade_kb_move[4],cascade_kb_sprint;
static int cascade_custom_selected(void) {
    const char *title = getenv("RECOMP_TITLE");
    char value[16];
    return title && !strcmp(title,"PCSB00232") &&
        !strcmp(settings_str("input_mode","auto",value,sizeof value),"pad") &&
        !strcmp(settings_str("padbind_cascade_device","standard",value,sizeof value),"custom");
}

int window_kb_count(void);
static void publish_prompt_pad(SDL_Gamepad *pad) {
    const int custom = cascade_custom_selected();
    SDL_GamepadType type = pad ? SDL_GetRealGamepadType(pad) : SDL_GAMEPAD_TYPE_UNKNOWN;
    if (pad && type <= SDL_GAMEPAD_TYPE_STANDARD) type = SDL_GetGamepadType(pad);
    if (custom || window_kb_count()==KB_N || (pad && type <= SDL_GAMEPAD_TYPE_STANDARD)) {
        char layout[24];
        settings_str(custom ? "padbind_cascade_custom_layout" : "padbind_cascade_layout",
            custom ? "playstation" : "auto",layout,sizeof layout);
        if (!strcmp(layout,"xbox")) type=SDL_GAMEPAD_TYPE_XBOXONE;
        else if (!strcmp(layout,"nintendo")) type=SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO;
        else if (custom || !strcmp(layout,"playstation")) type=SDL_GAMEPAD_TYPE_PS5;
        else if (!pad && window_kb_count()==KB_N) type=SDL_GAMEPAD_TYPE_XBOXONE;
    }
    __atomic_store_n(&prompt_pad_type, type, __ATOMIC_RELEASE);
}
static const char *pb_get(const char *key, void *u) { return settings_has(key) ? settings_str(key, "", (char *)u, 32) : NULL; }
/* a binding changes in the shared settings, or in this game's own file when it has its own ("bindings_own") */
static int binds_own(void) { return settings_int("bindings_own", 0) != 0; }
static void bind_put(const char *key, const char *v) { if (binds_own()) settings_set_own(key, v); else settings_set_str(key, v); }
int window_kb_count(void) {
	const char *title = getenv("RECOMP_TITLE");
	return title && !strcmp(title, "PCSB00232") ? KB_N : KB_SPRINT;
}
static int mouse_button_setting(const char *key, int fallback) {
	static const char *const labels[] = {"none", "left", "middle", "right", "x1", "x2"};
	char value[16];
	settings_str(key, labels[fallback], value, sizeof value);
	for (int i = 0; i < (int)SDL_arraysize(labels); i++) if (!strcmp(labels[i], value)) return i;
	return fallback;
}
static void kb_reload(void) {   /* the bindings from settings (at start, and when the menu closes: a rebind may have changed them) */
	const int count = window_kb_count();
	if (count == KB_N) {
		int fire = mouse_button_setting(CODBOD_MOUSE_FIRE_KEY, SDL_BUTTON_LEFT);
		int aim = mouse_button_setting(CODBOD_MOUSE_AIM_KEY, SDL_BUTTON_RIGHT);
		if (fire && fire == aim) { fire = SDL_BUTTON_LEFT; aim = SDL_BUTTON_RIGHT; }
		__atomic_store_n(&mouse_fire_button, fire, __ATOMIC_RELAXED);
		__atomic_store_n(&mouse_aim_button, aim, __ATOMIC_RELAXED);
	}
	for (int i = 0; i < count; i++) {
		char b[48]; const char *name = settings_str(kb_binds[i].key, kb_binds[i].def, b, sizeof b);
		SDL_Keycode k = SDL_GetKeyFromName(name);
		kb_binds[i].kc = k != SDLK_UNKNOWN || !*name ? k : SDL_GetKeyFromName(kb_binds[i].def);
	}
	char sb[16]; shoulders_swapped = !strcmp(settings_str("shoulder_buttons", "triggers", sb, sizeof sb), "bumpers");
	char pb[32]; pb_resolve(&pbind, pb_get, pb, shoulders_swapped); pb_loaded = 1;
	publish_prompt_bindings();
	if (count == KB_N) { window_reload_shortcut(); cascade_reload(); }
}
const char *window_kb_label(int i) { return i >= 0 && i < window_kb_count() ? kb_binds[i].label : ""; }
const char *window_kb_key_name(int i) { return i >= 0 && i < window_kb_count() ? SDL_GetKeyName(kb_binds[i].kc) : ""; }
void window_kb_bind(int i, SDL_Keycode k) {   /* the menu's Rebind: that action now on that key (a key another action had is taken from it) */
	const int count = window_kb_count();
	if (i < 0 || i >= count || k == SDLK_UNKNOWN || k == overlay_menu_key || k == SDLK_ESCAPE) return;   /* (the menu's own keys stay the menu's) */
	for (int j = 0; j < count; j++) if (j != i && kb_binds[j].kc == k) { kb_binds[j].kc = SDLK_UNKNOWN; bind_put(kb_binds[j].key, ""); }
	kb_binds[i].kc = k; bind_put(kb_binds[i].key, SDL_GetKeyName(k)); settings_save();
	publish_prompt_bindings();
}
void window_kb_reset(void) { const int count = window_kb_count(); for (int i = 0; i < count; i++) bind_put(kb_binds[i].key, kb_binds[i].def); settings_save(); kb_reload(); }
/* the controller's side, for the Controls page (overlay.cpp): action a's input (an id: SDL_GamepadButton, or 32/33 the
 * triggers, -1 none). The page labels them with the pad's own names; the file has SDL's */
int window_pad_count(void) { return PBA_N; }
int window_pad_input(int a) { if (!pb_loaded) kb_reload(); return a >= 0 && a < PBA_N ? pbind.in[a] : PBI_NONE; }
static void pad_store(int a) { char k[24]; bind_put(pb_key(a, k, sizeof k), pb_input_name(pbind.in[a])); }
int window_pad_bind(int a, int input) {   /* the action that lost the input to it, -1 none */
	if (!pb_loaded) kb_reload();
	PadBinds was = pbind; const int other = pb_set(&pbind, a, input);
	if (memcmp(&was, &pbind, sizeof pbind)) { pad_store(a); if (other >= 0) pad_store(other); settings_save(); publish_prompt_bindings(); }
	return other;
}
void window_pad_reset(void) {   /* every controller button back to the default (an empty value reads as the default, in the shared set or this game's own) */
	for (int a = 0; a < PBA_N; a++) { char k[24]; pb_key(a, k, sizeof k); if (binds_own()) settings_set_own(k, ""); else settings_set_str(k, ""); }
	settings_save(); kb_reload();
}
int window_binds_own(void) { return binds_own(); }
/* "Different buttons for this game": on, this game's file gets a copy of the buttons in use (keys and controller), which
 * the shared set no longer moves; off, that copy is dropped and the shared set reads again */
void window_binds_set_own(int on) {
	if (on == binds_own()) return;
	const int count = window_kb_count();
	if (on) {
		if (!pb_loaded) kb_reload();
		settings_set_own("bindings_own", "1");
		for (int i = 0; i < count; i++) settings_set_own(kb_binds[i].key, SDL_GetKeyName(kb_binds[i].kc));
		for (int a = 0; a < PBA_N; a++) pad_store(a);
	} else {
		for (int i = 0; i < count; i++) settings_clear_own(kb_binds[i].key);
		for (int a = 0; a < PBA_N; a++) { char k[24]; settings_clear_own(pb_key(a, k, sizeof k)); }
		settings_clear_own("bindings_own");
	}
	settings_save(); kb_reload();
}
int window_mouse_look_active(void) { return __atomic_load_n(&mouse_look_active, __ATOMIC_RELAXED); }
/* a game's raw-look hook, once per game frame: the mouse's motion since its last call, in counts (y down),
 * and whether the mouse is looking at all (0: nothing to apply, the deltas are 0) */
/* RECOMP_INPUT_MOUSE="from-to:dx,dy;...": mouse counts per call over presented-frame ranges -- a headless
 * test's mouse (the raw-look hooks), as RECOMP_INPUT_STICKS is its sticks (display.c) */
extern uint64_t display_frames(void);
float window_mouse_sens(void);
int window_mouse_invert(void);
/* Each row is presentation frame, batch duration in seconds, and signed Q8 deltas.
 * Keep empty batches as well: they are part of the filter's response. */
static void mouse_batch_record(uint64_t frame, float dt, int dx, int dy) {
	static int initialized;
	static FILE *file;
	static unsigned rows;
	if (!initialized) {
		initialized = 1;
		const char *path = getenv("RECOMP_MOUSE_BATCH_RECORD");
		if (path && *path) {
			file = fopen(path, "wx");
			if (!file) fprintf(stderr, "mouse batch record: cannot create %s\n", path);
		}
	}
	if (!file) return;
	fprintf(file, "%llu %.9g %d %d\n", (unsigned long long)frame, (double)dt, dx, dy);
	if (++rows == 262144) {
		fclose(file);
		file = NULL;
		fprintf(stderr, "mouse batch record: limit reached\n");
	}
}

static int frame_mouse_mode;
static int fixed_mouse_look;
int window_fixed_mouse_look(void) { return fixed_mouse_look; }
static int direct_mouse_angles;
int window_direct_mouse_angles(void) { return direct_mouse_angles; }
static int mouse_script(float *ix, float *iy);
static pthread_mutex_t frame_mouse_lock = PTHREAD_MUTEX_INITIALIZER;
static struct {
	int active, dx, dy;
	int direct_dx, direct_dy;
	uint64_t sampled, last_us, direct_since_us;
	uint8_t bytes[2];
} frame_mouse;

static void frame_mouse_capture(int captured) {
	pthread_mutex_lock(&frame_mouse_lock);
	if (frame_mouse.active != captured) {
		frame_mouse.active = captured;
		frame_mouse.sampled = UINT64_MAX;
		frame_mouse.last_us = 0;
		frame_mouse.dx = frame_mouse.dy = 0;
		frame_mouse.direct_dx = frame_mouse.direct_dy = 0;
		frame_mouse.direct_since_us = 0;
	}
	pthread_mutex_unlock(&frame_mouse_lock);
}

static int frame_mouse_accumulate(int count, int extra) {
	const int64_t total = (int64_t)count + extra;
	const int limit = 1 << 24;
	return total > limit ? limit : total < -limit ? -limit : (int)total;
}

static void frame_mouse_event(int dx, int dy) {
	pthread_mutex_lock(&frame_mouse_lock);
	if (frame_mouse.active) {
		frame_mouse.dx = frame_mouse_accumulate(frame_mouse.dx, dx);
		frame_mouse.dy = frame_mouse_accumulate(frame_mouse.dy, dy);
        if (direct_mouse_angles) {
            uint64_t now = now_us();
            if (!frame_mouse.direct_since_us || now - frame_mouse.direct_since_us > 100000) {
                frame_mouse.direct_dx = frame_mouse.direct_dy = 0;
                frame_mouse.direct_since_us = now;
            }
            frame_mouse.direct_dx = frame_mouse_accumulate(frame_mouse.direct_dx, dx);
            frame_mouse.direct_dy = frame_mouse_accumulate(frame_mouse.direct_dy, dy);
        }
	}
	pthread_mutex_unlock(&frame_mouse_lock);
}

int window_take_direct_mouse_look(float *dx, float *dy) {
    if (!direct_mouse_angles) return 0;
    pthread_mutex_lock(&frame_mouse_lock);
    const int active = frame_mouse.active;
    if (active) {
        const int recent = frame_mouse.direct_since_us &&
                           now_us() - frame_mouse.direct_since_us <= 100000;
        *dx = recent ? frame_mouse.direct_dx / 256.0f : 0;
        *dy = recent ? frame_mouse.direct_dy / 256.0f : 0;
        frame_mouse.direct_dx = frame_mouse.direct_dy = 0;
        frame_mouse.direct_since_us = 0;
    }
    pthread_mutex_unlock(&frame_mouse_lock);
    if (active) return 1;

    /* Scripted deltas use the same angle path for runtime verification. */
    static _Thread_local uint64_t last_script_frame = UINT64_MAX;
    *dx = *dy = 0;
    if (!mouse_script(dx, dy)) return 0;
    const uint64_t frame = display_frames();
    if (frame == last_script_frame) *dx = *dy = 0;
    last_script_frame = frame;
    return 1;
}

static void frame_mouse_sample(uint8_t look[2]) {
	if (!window_mouse_look_active()) return;
	pthread_mutex_lock(&frame_mouse_lock);
	if (frame_mouse.active) {
		const uint64_t frame = display_frames();
		if (frame != frame_mouse.sampled) {
			extern int display_frame_rate_60(void);
			const uint64_t now = now_us();
			const float nominal = display_frame_rate_60() ? 1.0f / 60 : 1.0f / 30;
			const float dt = frame_mouse.last_us ? fmaxf(0.5f * nominal, fminf(0.1f, (now - frame_mouse.last_us) / 1e6f)) : nominal;
			const char *deadzone = getenv("RECOMP_MOUSE_DEADZONE");
			const float dz = fminf(1, fmaxf(0, (float)settings_float("mouse_deadzone", deadzone ? atof(deadzone) : 0.22)));
			float velocity[2];
			frame_look_step(velocity, frame_mouse.dx / 256.0f, frame_mouse.dy / 256.0f, dt,
			                window_mouse_sens(), window_mouse_invert());
			paced_look_bytes(velocity, 8, dz, frame_mouse.bytes);
			mouse_batch_record(frame, dt, frame_mouse.dx, frame_mouse.dy);
			frame_mouse.dx = frame_mouse.dy = 0;
			frame_mouse.last_us = now;
			frame_mouse.sampled = frame;
		}
		memcpy(look, frame_mouse.bytes, 2);
	}
	pthread_mutex_unlock(&frame_mouse_lock);
}

int window_mouse_batch_replay(uint64_t frame, uint8_t out[2]) {
	static int initialized, mode, invert, has_row;
	static FILE *file;
	static float sens, dz, velocity[2], dt;
	static int dx, dy;
	static unsigned long long row_frame;
	static uint64_t processed = UINT64_MAX;
	static uint8_t bytes[2] = {128, 128};
	if (!initialized) {
		initialized = 1;
		const char *path = getenv("RECOMP_MOUSE_BATCH_REPLAY");
		if (!path || !*path) return 0;
		file = fopen(path, "r");
		if (!file) { fprintf(stderr, "mouse batch replay: cannot open %s\n", path); return 0; }
		const char *pace = getenv("RECOMP_CODBOD_MOUSE_PACING");
		const int profile = pace ? atoi(pace) : 4;
		mode = profile >= 0 && profile <= 8 ? profile : 4;
		sens = window_mouse_sens();
		invert = window_mouse_invert();
		const char *deadzone = getenv("RECOMP_MOUSE_DEADZONE");
		dz = (float)settings_float("mouse_deadzone", deadzone ? atof(deadzone) : mode >= 3 ? 0.22 : 0.2);
		if (mode >= 3) dz = fminf(1, fmaxf(0, dz));
		has_row = fscanf(file, "%llu %f %d %d", &row_frame, &dt, &dx, &dy) == 4;
	}
	if (!file) return 0;
	if (frame != processed) {
		int current_batch = 0;
		float batch_x = 0, batch_y = 0, batch_dt = 0;
		while (has_row && row_frame <= frame) {
			if (isfinite(dt) && dt > 0 && dt <= 0.1f) {
				if (mode == 8) {
					batch_x += dx / 256.0f;
					batch_y += dy / 256.0f;
					batch_dt += dt;
				} else if (mode) paced_look_step(velocity, dx / 256.0f, dy / 256.0f, dt, sens, invert, mode);
				else legacy_look_step(velocity, dx / 256.0f, dy / 256.0f, dt, sens, invert);
				current_batch = 1;
			}
			has_row = fscanf(file, "%llu %f %d %d", &row_frame, &dt, &dx, &dy) == 4;
		}
		if (mode == 8) frame_look_step(velocity, batch_x, batch_y, batch_dt, sens, invert);
		else if (!current_batch) {
			extern int display_frame_rate_60(void);
			const float frame_dt = display_frame_rate_60() ? 1.0f / 60 : 1.0f / 30;
			if (mode) paced_look_step(velocity, 0, 0, frame_dt, sens, invert, mode);
			else legacy_look_step(velocity, 0, 0, frame_dt, sens, invert);
		}
		paced_look_bytes(velocity, mode, dz, bytes);
		processed = frame;
	}
	memcpy(out, bytes, sizeof bytes);
	return 1;
}

static int mouse_script(float *ix, float *iy) {
	static const char *s = (const char *)-1; if (s == (const char *)-1) s = getenv("RECOMP_INPUT_MOUSE");
	int hit = 0; uint64_t f = display_frames();
	for (const char *q = s; q && *q; ) {
		unsigned long a = strtoul(q, (char **)&q, 10), z = a; float vx = 0, vy = 0;
		if (*q == '-') z = strtoul(q + 1, (char **)&q, 10);
		if (*q == ':') { vx = strtof(q + 1, (char **)&q); if (*q == ',') vy = strtof(q + 1, (char **)&q); }
		if (f >= a && f <= z) { *ix += vx; *iy += vy; hit = 1; }
		if (*q == ';') q++; else break;
	}
	return hit;
}
int window_mouse_delta(float *dx, float *dy) {
	int x = __atomic_exchange_n(&mouse_dx_q8, 0, __ATOMIC_RELAXED), y = __atomic_exchange_n(&mouse_dy_q8, 0, __ATOMIC_RELAXED);
	raw_taken_us = now_us();
	float ix = 0, iy = 0; int scripted = mouse_script(&ix, &iy);
	if (!rel_on && !scripted) { *dx = *dy = 0; return 0; }
	*dx = (rel_on ? x / 256.0f : 0) + ix; *dy = (rel_on ? y / 256.0f : 0) + iy; return 1;
}
float window_mouse_sens(void) { return (float)settings_float("mouse_sens", 1.0); }
int window_mouse_invert(void) { return settings_int("mouse_invert", 0) != 0; }
/* direct mouse aim (raw look: a game's hook writing mouse counts into its camera, hooks.c), the menu's Mouse aim and F8
 * live (setting raw_look): on by default in a played run -- a game with no such hook, or a hook not in play, leaves the
 * motion to the stick stand-in above by itself, so it never takes the mouse look away. Off: always the stand-in, which
 * the stick's own curve and speed make stepped and late (a fresh install's Killzone, 2026-10-22). A scripted run
 * (RECOMP_HEADLESS) keeps the stand-in, as its recorded input was made with */
static int raw_look = -1;
int window_raw_look(void) {
	if (raw_look < 0) raw_look = getenv("RECOMP_RAW_LOOK") ? atoi(getenv("RECOMP_RAW_LOOK")) != 0 : settings_int("raw_look", getenv("RECOMP_HEADLESS") ? 0 : 1) != 0;   /* (RECOMP_RAW_LOOK: a test's) */
	return raw_look;
}
void window_set_raw_look(int on) { raw_look = on != 0; settings_set_int("raw_look", raw_look); settings_save(); }
static void raw_look_toggle(void) {
	window_set_raw_look(!window_raw_look());
	overlay_toast_titled("Mouse aim", raw_look ? "Direct: the game turns as far as the mouse moves [F8]" : "Stick: the mouse drives the right stick [F8]", 3.0);
}
static int kb_find(SDL_Keycode k) { for (int i = 0; i < KB_N; i++) if (kb_binds[i].kc == k && k != SDLK_UNKNOWN) return i; return -1; }

/* ---- aspect modes (the overlay's Display page, settings key "aspect"): how the Vita's 960x544
 * picture meets a window of any other shape. fit (today's default): letterbox, the whole picture
 * visible, bars where it doesn't reach. stretch: fills the window, non-uniform scale, no bars, the
 * picture distorted. fill: uniform scale to cover the window with no bars, cropping whatever
 * overhangs on one axis, centred. One function computes both rects (the window.c present loop's
 * blit source/destination AND mouse_to_touch's inverse of it) so a touch always lands under the
 * pixel it looks like it's under, in every mode -- see present_rect's own comment. */
enum { ASPECT_FIT, ASPECT_STRETCH, ASPECT_FILL };
static int aspect_mode = ASPECT_FIT;
static const char *aspect_name(int m) { return m == ASPECT_STRETCH ? "stretch" : m == ASPECT_FILL ? "fill" : "fit"; }
int codbod_auto_display(void);
int window_get_aspect(void) { return codbod_auto_display() ? ASPECT_FIT : aspect_mode; }
void window_set_aspect(int mode) {
	if (codbod_auto_display() || mode < ASPECT_FIT || mode > ASPECT_FILL) return;
	aspect_mode = mode;
	settings_set_str("aspect", aspect_name(mode)); settings_save();
}
int window_get_fullscreen(void) { return win && (SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN) != 0; }
static void save_window_preference(const char *key, int value) {
    const char *title = getenv("RECOMP_TITLE");
    if (title && !strcmp(title, "PCSB00232")) {
        char text[16];
        snprintf(text, sizeof text, "%d", value);
        settings_set_own(key, text);
    } else {
        settings_set_int(key, value);
    }
    settings_save();
}
void window_set_fullscreen(int on) {
	if (win) SDL_SetWindowFullscreen(win, on != 0);
	save_window_preference("fullscreen", on != 0);
}
/* ---- wider aspect ratios (settings "aspect_ratio": native | 21:9 | 32:9 | window): the factor k the game's
 * horizontal view is widened by -- its camera hook (hooks.c, aspect_widen) builds the projection that
 * much wider into the same 960x544 frame, and the window shows that frame k times wider than native.
 * Only for a game whose conf declares such a hook (RECOMP_ASPECT_HOOK=1 in its RUN_ENV): without one the
 * picture would only be stretched. 1 = native (960:544, 1.765:1). */
static volatile uint32_t win_pw, win_ph;   /* the swapchain's size in pixels, as the present loop last saw it */
/* The title camera reports actual perspective-frame activity. Menus and videos
 * keep their authored canvas after the camera stops producing frames. */
static uint64_t codbod_projection_until;
int codbod_auto_display(void) {
    static int enabled = -1;
    if (enabled < 0) { const char *title = getenv("RECOMP_TITLE"); enabled = title && !strcmp(title, "PCSB00232"); }
    return enabled;
}
float window_codbod_projection(void) {
    const uint32_t width = win_pw, height = win_ph;
    if (!width || !height || !codbod_auto_display()) return 1.0f;
    __atomic_store_n(&codbod_projection_until, display_frames() + 2, __ATOMIC_RELAXED);
    return ((float)width / (float)height) / (960.0f / 544.0f);
}
int window_aspect_supported(void) { static int v = -1; if (v < 0) { const char *e = getenv("RECOMP_ASPECT_HOOK"); v = e && *e == '1'; } return v; }
float window_aspect_widen(void) {
	if (codbod_auto_display()) {
        const uint64_t until = __atomic_load_n(&codbod_projection_until, __ATOMIC_RELAXED);
        const uint32_t width = win_pw, height = win_ph;
        return until && display_frames() <= until && width && height ? ((float)width / (float)height) / (960.0f / 544.0f) : 1.0f;
    }
    if (!window_aspect_supported()) return 1.0f;
	static const char *env = (const char *)-1; if (env == (const char *)-1) env = getenv("RECOMP_ASPECT");   /* (read once: this runs per draw) */
	char b[16]; if (env) snprintf(b, sizeof b, "%s", env); else settings_str("aspect_ratio", "native", b, sizeof b);   /* RECOMP_ASPECT wins (headless tests) */
	const float native = 960.0f / 544.0f;
	float a = !strcmp(b, "21:9") ? 21.0f / 9.0f : !strcmp(b, "32:9") ? 32.0f / 9.0f : 0;
	if (!strcmp(b, "window") && win_pw && win_ph) a = (float)win_pw / (float)win_ph;
	float k = a > 0 ? a / native : 1.0f;
	return k < 1.02f ? 1.0f : k > 2.5f ? 2.5f : k;   /* narrower than native: native (letterboxed as before) */
}
/* the visible source sub-rect (sx,sy,sw,sh: fit/stretch show it all; fill crops it, centred, to the
 * window's own aspect) and where it lands in the window (dx,dy,dw,dh) -- source and window sizes in
 * any consistent unit (window points for mouse_to_touch's 960x544; actual texture pixels, which may
 * be render-scaled, for the present loop's blit): the aspect ratio is the same either way (960:544),
 * so both callers get the same rects as fractions of their own inputs. */
static void present_rect(float ww, float wh, float sw, float sh,
                          float *sx, float *sy, float *sw_out, float *sh_out,
                          float *dx, float *dy, float *dw, float *dh) {
	switch (codbod_auto_display() ? ASPECT_FIT : aspect_mode) {
	case ASPECT_STRETCH:
		*sx = 0; *sy = 0; *sw_out = sw; *sh_out = sh;
		*dx = 0; *dy = 0; *dw = ww; *dh = wh;
		break;
	case ASPECT_FILL: {
		float wa = ww / wh, sa = (960.0f / 544.0f) * window_aspect_widen();   /* the picture's shape, whatever the frame's pixel ratio (gfx_gpu.c may render it wider) */
		if (wa > sa) { *sw_out = sw; *sh_out = sh * sa / wa; *sx = 0; *sy = (sh - *sh_out) * 0.5f; }
		else { *sh_out = sh; *sw_out = sw * wa / sa; *sy = 0; *sx = (sw - *sw_out) * 0.5f; }
		*dx = 0; *dy = 0; *dw = ww; *dh = wh;
		break;
	}
	default: {   /* ASPECT_FIT: the whole frame, letterboxed, shown window_aspect_widen() times wider than native */
		float ew = sh * (960.0f / 544.0f) * window_aspect_widen();   /* the picture's width at this height: its shape, not the frame's pixel ratio (gfx_gpu.c may render it wider) */
		float s = ww / ew < wh / sh ? ww / ew : wh / sh;
		*sx = 0; *sy = 0; *sw_out = sw; *sh_out = sh;
		*dw = ew * s; *dh = sh * s; *dx = (ww - *dw) * 0.5f; *dy = (wh - *dh) * 0.5f;
	}
	}
}
/* the mouse (window points) as a front-panel position, through present_rect's own picture (fit,
 * stretch or filled and cropped). Outside the visible picture: 0, unless clamping a drag to its
 * edge. present_rect's source rect is in 960x544 "screen" points; the touch panel is exactly double
 * that in both axes (1920x1088), as the hardware's panel is to its screen. */
static void touch_canvas_rect(float *dx, float *dy, float *dw, float *dh) {
	if (!codbod_auto_display()) return;
	float hx, hy;
	codbod_canvas_scale(window_aspect_widen(), &hx, &hy);
	*dx += *dw * (1.f - hx) * .5f; *dw *= hx;
	*dy += *dh * (1.f - hy) * .5f; *dh *= hy;
}
static int mouse_to_touch(float mx, float my, int clamp, int *tx, int *ty) {
	int w = 0, h = 0; SDL_GetWindowSize(win, &w, &h);
	if (w <= 0 || h <= 0) return 0;
	float sx, sy, sw, sh, dx, dy, dw, dh;
	present_rect((float)w, (float)h, 960.f, 544.f, &sx, &sy, &sw, &sh, &dx, &dy, &dw, &dh);
	touch_canvas_rect(&dx, &dy, &dw, &dh);
	float u = (mx - dx) / dw, v = (my - dy) / dh;
	if (!clamp && (u < 0 || u >= 1 || v < 0 || v >= 1)) return 0;
	u = u < 0 ? 0 : u > 0.9999f ? 0.9999f : u; v = v < 0 ? 0 : v > 0.9999f ? 0.9999f : v;
	float px = sx + u * sw, py = sy + v * sh;   /* a point in the 960x544 screen, inside the visible crop */
	*tx = (int)(px * 2.f); *ty = (int)(py * 2.f);
	return 1;
}

/* Renewed by authenticated UI draws. Expiration also handles mission restarts
 * and leaving the targeting view without a mouse release. */
static uint64_t codbod_touch_seen, codbod_streak_seen;
void window_codbod_touch_interaction_hint(void) {
	__atomic_store_n(&codbod_touch_seen, SDL_GetTicksNS(), __ATOMIC_RELAXED);
}
void window_codbod_streak_button_hint(void) {
	__atomic_store_n(&codbod_streak_seen, SDL_GetTicksNS(), __ATOMIC_RELAXED);
}
static int codbod_touch_recent(uint64_t *stamp) {
	const uint64_t then = __atomic_load_n(stamp, __ATOMIC_RELAXED);
	return then && SDL_GetTicksNS() - then < 300000000ull;
}

static int codbod_touch_interaction_active(void) {
	return codbod_touch_recent(&codbod_touch_seen) && !(codbod_menu_owns_cursor() && codbod_menu_active());
}

static int codbod_streak_aiming, codbod_streak_r2_blocked;

/* The renderer moves the button; the game's touch hitbox is still authored.
 * Convert one mouse contact back through that same uniform HUD transform. */
static int codbod_streak_touch(int *tx, int *ty) {
	if (codbod_touch_interaction_active() || !codbod_touch_recent(&codbod_streak_seen)) return 1;
	const CodBodHudWidget *widget = &codbod_hud_widgets[CODBOD_STREAK_BUTTON];
	const float x = 0.5f * *tx, y = 0.5f * *ty;
	const int authored = x >= widget->left && x <= widget->right && y >= widget->top && y <= widget->bottom;
	if (!settings_int("codbod_hud_streak_button", 1)) return !authored;
	const float scale = codbod_hud_scale_factor((float)settings_float("codbod_hud_streak_button_scale", 100));
	const float dx = codbod_hud_offset((float)settings_float("codbod_hud_streak_button_x", 0), widget->left, widget->right, 960, scale);
	const float dy = codbod_hud_offset((float)settings_float("codbod_hud_streak_button_y", 0), widget->top, widget->bottom, 544, scale);
	const float cx = (widget->left + widget->right) * 0.5f, cy = (widget->top + widget->bottom) * 0.5f;
	const float gx = cx + (x - cx - dx) / scale, gy = cy + (y - cy - dy) / scale;
	if (gx >= widget->left && gx <= widget->right && gy >= widget->top && gy <= widget->bottom) {
		*tx = (int)lroundf(2 * gx);
		*ty = (int)lroundf(2 * gy);
		return 1;
	}
	return !authored;
}

/* the inverse, for drawing a touch where it lands: a panel point (front coordinates; the rear panel's
 * are the same space) to window points */
static void touch_to_point(int tx, int ty, float *x, float *y) {
	int w = 0, h = 0; SDL_GetWindowSize(win, &w, &h);
	float sx, sy, sw, sh, dx, dy, dw, dh;
	present_rect((float)w, (float)h, 960.f, 544.f, &sx, &sy, &sw, &sh, &dx, &dy, &dw, &dh);
	touch_canvas_rect(&dx, &dy, &dw, &dh);
	*x = dx + (tx * 0.5f - sx) / sw * dw; *y = dy + (ty * 0.5f - sy) / sh * dh;
}

/* ---- the Controls page (read-only): the GAME's controls -- the mappings kb_binds (the defaults; rebindable)/pad_bit (below) and
 * mouse_to_touch (above) actually implement, kept here as one small table so the overlay can show them
 * without reaching into this file's own logic. Keep in sync with those if a binding changes. The host's
 * own hotkeys (F1, F2, F10, F12, Guide, R3, the menu bar) are overlay.cpp's shortcuts table: keep that in
 * sync with the event loop below. */
static const char *const ctrl_rows[][3] = {
	{"Left / right stick", "WASD / the mouse", "Left / right stick"},
	{"Front touch panel", "Left mouse button (click, drag); hold Alt first while the mouse looks; a swipe prompt: just drag; a two-finger turn: hold and drag down / up; a touchscreen: touch the picture", ""},
	{"Rear touch panel", "Right mouse button (click, drag); hold Alt first while the mouse looks; a touchscreen: touch with the rear cursor button held", ""},
	{"Motion sensor (tilt, aim)", "--", ""},
	{"A PS TV layout's L2 / R2 / L3 / R3 (controller only)", "--", ""},
};
/* the pad column is made from the bindings, named by the page's labeller (overlay.cpp: the pad's own names) */
static const char *(*pad_labeller)(int input);
void window_set_pad_labeller(const char *(*f)(int input)) { pad_labeller = f; }
extern int display_pstv_looked(void);
int window_controls_count(void) { return (int)(sizeof ctrl_rows / sizeof ctrl_rows[0]) - !display_pstv_looked(); }   /* (the last row: a PS TV layout's, only in a game that has one) */
void window_controls_row(int i, const char **action, const char **key, const char **pad) {
	static char buf[sizeof ctrl_rows / sizeof ctrl_rows[0]][320];
	if (i < 0 || i >= window_controls_count()) { *action = *key = *pad = ""; return; }
	*action = ctrl_rows[i][0]; *key = ctrl_rows[i][1]; *pad = ctrl_rows[i][2];
	if (!pb_loaded) kb_reload();
	#define LAB(a) (pad_labeller ? pad_labeller(pbind.in[a]) : pb_input_name(pbind.in[a]))
	if (i == 1 || i == 2) {
		const int rear = i == 2;
		const char *title = getenv("RECOMP_TITLE");
		if (title && !strcmp(title, "PCSB00232")) {
			*action = rear ? "Hold breath (rear touch)" : "Equipment, melee and targeting (front touch)";
			*key = rear ? "Right click. Hold Alt first while mouse look is active."
			            : "Left click on the visible action. Hold Alt first while mouse look is active.";
		}
		const char *modifier = LAB(rear ? PBA_R2 : PBA_L2);
		snprintf(buf[i], sizeof buf[i], rear ?
			"Hold %s with the touchpad, or use a stick + %s / %s / %s while holding it." :
			"Touchpad; or hold %s: a stick + %s / %s / %s. Use both sticks for two fingers.",
			modifier, LAB(PBA_CROSS), LAB(PBA_L), LAB(PBA_R));
		*pad = buf[i];
	} else if (i == 3) { snprintf(buf[i], sizeof buf[i], "Gyro (DS4/DualSense); %s recentres", LAB(PBA_R3)); *pad = buf[i]; }
	else if (i == 4) { snprintf(buf[i], sizeof buf[i], "%s / %s / %s / %s", LAB(PBA_L2), LAB(PBA_R2), LAB(PBA_L3), LAB(PBA_R3)); *pad = buf[i]; }
	#undef LAB
}
int window_touch(int *x, int *y) { *x = touch_x; *y = touch_y; return touch_down; }
/* A game hook's word that the game wants a front-panel swipe now (Killzone: a brutal melee / interrogation gesture window):
 * with the mouse captured (keyboard + mouse), the left button then drags a touch instead of firing -- from the panel's
 * centre, moved by the mouse's motion -- so a quick drag lands inside the window. Without it a swipe meant Alt for the
 * cursor, finding the spot, then dragging, and the window was over (found in testing, 2026-10-19). Valid for 200 ms a call. */
static uint64_t gesture_hint_ns;
void window_touch_gesture_hint(void) { __atomic_store_n(&gesture_hint_ns, SDL_GetTicksNS(), __ATOMIC_RELAXED); }
/* (never in a PS TV layout: no touch screen there, and its prompts want the stick itself, which a swipe would have muted) */
extern int display_pstv_active(void);
static int gesture_wanted(void) { uint64_t t = __atomic_load_n(&gesture_hint_ns, __ATOMIC_RELAXED); return t && SDL_GetTicksNS() - t < 200000000ull && !display_pstv_active(); }
static int gesture_drag;   /* the left button is dragging a touch (gesture_wanted when it went down) */
/* ... and with a pad: while the window is open a flick of the right stick is a swipe that way -- a touch from the panel's centre
 * 450 points out over 80 ms (the stick muted for the game meanwhile). Pressing a bumper, moving the cursor and dragging with
 * Cross never fit a 0.8 s interrogation window (found in testing, 2026-10-20). Another flick needs the stick back near the centre. */
static volatile int flick_down, flick_x, flick_y;
static uint64_t gesture_t0;
/* A game hook's word that the game wants a two-finger twist now (Killzone: a valve or an explosive being planted -- two
 * touches anywhere on the front panel, turned by how much the line between them turns). The pad: each stick is a thumb
 * on the wheel -- its finger sits out from the panel's centre the way the stick points, so both sticks pushed apart and rolled
 * the same way turn the line between them (one stick rolled around the other at rest does too); the fingers are down while
 * either stick is out, and the game sees the sticks centred meanwhile. Keyboard + mouse: the left button grips (two fingers
 * either side of the centre) and dragging down turns them clockwise, up anticlockwise; the camera stays. Settled on this
 * design, 2026-10-20 (two cursors with a press held made rolling them around each other too fiddly). Valid for 200 ms a call. */
static uint64_t twist_hint_ns;
void window_touch_twist_hint(void) { __atomic_store_n(&twist_hint_ns, SDL_GetTicksNS(), __ATOMIC_RELAXED); }
static int twist_wanted(void) { uint64_t t = __atomic_load_n(&twist_hint_ns, __ATOMIC_RELAXED); return t && SDL_GetTicksNS() - t < 200000000ull && !display_pstv_active(); }   /* (nor this) */
static volatile int twist_down, twist_x[2], twist_y[2];
static int twist_drag, twist_pad;   /* the left button / the sticks hold the twist's fingers down */
static float twist_ang;             /* the left button's twist: radians, clockwise on the panel */
static void twist_place(float a) {  /* the left button's two fingers, 300 points either side of the centre at angle a */
	const int dx = (int)lroundf(cosf(a) * 300), dy = (int)lroundf(sinf(a) * 300);
	twist_x[0] = 960 - dx; twist_y[0] = 544 - dy; twist_x[1] = 960 + dx; twist_y[1] = 544 + dy;
}
/* every contact on a panel now (port 0 front, 1 rear), each with a key that stays the same while
 * it's held (display.c gives each new key a new report id): 1 the mouse, 2 / 3 the bumper cursors, 4 a flick,
 * 5 / 6 a twist, 10+n touchpad finger n, 20+n touchscreen finger n. Returns how many, at most `max`. */
static int last_touch_key[2];   /* the input behind each panel's latest contact (window_last_touch_key) */
int window_last_touch_key(int port) { return last_touch_key[port & 1]; }
int window_touch_contacts(int port, int *keys, int *xs, int *ys, int max) {
	int n = 0;
	#define ADD(k, x, y) do { if (n < max) { keys[n] = (k); xs[n] = (x); ys[n] = (y); n++; } } while (0)
	if (port == 0 && touch_down) { ADD(1, touch_x, touch_y); if (hold_due(&hold_mouse[0])) touch_down = 0; }
	if (port == 1 && mouse_rear_down) { ADD(1, mouse_rear_x, mouse_rear_y); if (hold_due(&hold_mouse[1])) mouse_rear_down = 0; }
	if (cur_down && cur_mode == port + 1) ADD(2, cur_x[port], cur_y[port]);
	if (cur_down && cur2_on && cur_mode == port + 1) ADD(3, cur2_x[port], cur2_y[port]);   /* (the second cursor: key 3) */
	if (port == 0 && flick_down) ADD(4, flick_x, flick_y);   /* (a right-stick flick's swipe: key 4) */
	if (port == 0 && twist_down) { ADD(5, twist_x[0], twist_y[0]); ADD(6, twist_x[1], twist_y[1]); }   /* (a twist's two fingers: keys 5, 6) */
	for (int i = 0; i < TP_FINGERS; i++) if (tp_down[i] && tp_port[i] == port) { ADD(10 + i, tp_x[i], tp_y[i]); if (hold_due(&hold_tp[i])) tp_down[i] = 0; }
	for (int i = 0; i < ST_FINGERS; i++) if (st_down[i] && st_port[i] == port) { ADD(20 + i, st_x[i], st_y[i]); if (hold_due(&hold_st[i])) st_down[i] = 0; }   /* (a touchscreen's fingers: keys 20+) */
	#undef ADD
	cascade_collect(port,keys,xs,ys,max,&n);
	if (n && port >= 0 && port < 2) last_touch_key[port] = keys[0];
	return n;
}
static int clampi(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
static int touchpad_active(void) { for (int i = 0; i < TP_FINGERS; i++) if (tp_down[i]) return 1; return 0; }
/* everything gamepad touch holds, let go: the menu opened, or the pad went away */
static void gamepad_touch_release(void) {
	motion_pause();   /* (and the gyro: the next sample starts a fresh interval) */
	codbod_gyro_gate(0);
	for (int i = 0; i < TP_FINGERS; i++) tp_down[i] = 0;
	cur_down = 0; cur_mode = 0; lb_held = rb_held = 0; ltrig_on = rtrig_on = 0; ptrig[0] = ptrig[1] = 0;
	cur2_on = 0; cur_used_l = cur_used_r = 0; cur_cross = cur_trig[0] = cur_trig[1] = 0; trig_touch[0] = trig_touch[1] = 0;
	twist_pad = 0; twist_down = twist_drag;
	mouse_rear_down = 0;
	for (int i = 0; i < ST_FINGERS; i++) st_down[i] = 0;   /* (and the screen's fingers: the menu takes the screen) */
}
/* A touchscreen (SDL's direct touch devices: a laptop's or a handheld's screen; a trackpad's fingers stay the mouse, unless
 * RECOMP_TOUCH_ANY=1, which takes any touch device's, a Mac trackpad's included, as the screen's: a multi-touch test without a
 * touchscreen). Each finger is a contact of its own on the front panel where it lands on the picture (one on the bars touches
 * nothing), held as it moves (clamped to the picture's edge), the rear panel's instead when RB is held as it lands, as the
 * touchpad's are. Six at once, the front panel's own limit. */
static int touch_any(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_TOUCH_ANY") != 0; return v; }
#define SCRIPT_TOUCH_ID ((SDL_TouchID)0x6e746976)   /* finger_script's device */
/* RECOMP_FINGER_SCRIPT="frame:down|move|up:finger:x,y;..." (x, y 0-1 across the window): those finger events pushed into SDL's
 * queue at those frames, a touchscreen of their own -- screen_finger's test without one (the windowed loop: a window is needed) */
static void finger_script(void) {
	static const char *p = (const char *)1; if (p == (const char *)1) p = getenv("RECOMP_FINGER_SCRIPT");
	extern uint64_t display_frames(void);
	while (p && *p) {
		unsigned long long f; char kind[8]; unsigned id; float x = 0, y = 0;
		const int n = sscanf(p, "%llu:%7[a-z]:%u:%f,%f", &f, kind, &id, &x, &y);
		if (n < 3) { p = 0; break; }
		if (display_frames() < f) break;
		SDL_Event ev; SDL_zero(ev);
		ev.type = !strcmp(kind, "down") ? SDL_EVENT_FINGER_DOWN : !strcmp(kind, "up") ? SDL_EVENT_FINGER_UP : SDL_EVENT_FINGER_MOTION;
		ev.tfinger.touchID = SCRIPT_TOUCH_ID; ev.tfinger.fingerID = (SDL_FingerID)id + 1; ev.tfinger.x = x; ev.tfinger.y = y; ev.tfinger.pressure = 1;
		SDL_PushEvent(&ev);
		fprintf(stderr, "    finger script: frame %llu: %s finger %u at %.3f,%.3f\n", (unsigned long long)display_frames(), kind, id, x, y);
		p = strchr(p, ';'); if (p) p++;
	}
}
static void screen_finger(const SDL_Event *e) {
	if (!touch_any() && e->tfinger.touchID != SCRIPT_TOUCH_ID && SDL_GetTouchDeviceType(e->tfinger.touchID) != SDL_TOUCH_DEVICE_DIRECT) return;
	int w = 0, h = 0; SDL_GetWindowSize(win, &w, &h);
	const float mx = e->tfinger.x * (float)w, my = e->tfinger.y * (float)h;   /* (SDL's finger positions: 0-1 across the window) */
	int k = -1, free_k = -1;
	for (int i = 0; i < ST_FINGERS; i++) { if (st_down[i] && st_id[i] == e->tfinger.fingerID) k = i; else if (!st_down[i] && free_k < 0) free_k = i; }
	if (e->type == SDL_EVENT_FINGER_UP || e->type == SDL_EVENT_FINGER_CANCELED) { if (k >= 0 && (e->type == SDL_EVENT_FINGER_CANCELED || hold_release(&hold_st[k]))) st_down[k] = 0; return; }
	int tx, ty;
	if (k < 0) {   /* a new finger (a motion of one that landed on the bars is ignored) */
		if (e->type != SDL_EVENT_FINGER_DOWN || free_k < 0 || !mouse_to_touch(mx, my, 0, &tx, &ty)) return;
		k = free_k; st_id[k] = e->tfinger.fingerID; st_port[k] = rb_held; hold_down(&hold_st[k]);
	} else if (!mouse_to_touch(mx, my, 1, &tx, &ty)) return;
	st_x[k] = tx; st_y[k] = st_port[k] ? clampi(ty, REAR_Y0, REAR_Y1) : ty;
	st_down[k] = 1;
}

int window_active(void) { return active; }

static SDL_GPUDevice *gpu;
void *window_gpu_device(void) { return gpu; }   /* for a future gfx_gpu.c */
void *window_handle(void) { return win; }

/* ---- audio: one SDL stream and one independently pausable logical device per Vita output port.
 * Output queues the samples and blocks while more than a few buffers wait, so the game is paced
 * by the sound card as on the hardware */
static SDL_AudioStream *streams[8];
static uint32_t afreq[8], achan[8];
static int nstreams;
static volatile int sfree[8];   /* a released port's stream (audio_close), still bound to the device, for the next open */
static int audio_primed[8];
static int audio_reservoir_port[8];
/* Optional development backend. Its state belongs to the audio port. */
static struct {
	void *(*create)(int, int);
	void (*destroy)(void *);
	void (*speed)(void *, float);
	int (*write)(void *, const short *, int);
	int (*read)(void *, short *, int);
} audio_tempo;
static void *audio_tempo_port[8];
static float audio_tempo_queue[8], audio_tempo_speed[8];
static pthread_once_t audio_tempo_once = PTHREAD_ONCE_INIT;
static void audio_tempo_load(void) {
	const char *path = getenv("RECOMP_CODBOD_AUDIO_TEMPO_LIBRARY");
	if (!path || !*path) return;
	SDL_SharedObject *lib = SDL_LoadObject(path);
	if (!lib) { fprintf(stderr, "audio tempo: %s\n", SDL_GetError()); return; }
	audio_tempo.create = (void *(*)(int, int))SDL_LoadFunction(lib, "sonicCreateStream");
	audio_tempo.destroy = (void (*)(void *))SDL_LoadFunction(lib, "sonicDestroyStream");
	audio_tempo.speed = (void (*)(void *, float))SDL_LoadFunction(lib, "sonicSetSpeed");
	audio_tempo.write = (int (*)(void *, const short *, int))SDL_LoadFunction(lib, "sonicWriteShortToStream");
	audio_tempo.read = (int (*)(void *, short *, int))SDL_LoadFunction(lib, "sonicReadShortFromStream");
	if (!audio_tempo.create || !audio_tempo.destroy || !audio_tempo.speed || !audio_tempo.write || !audio_tempo.read) {
		memset(&audio_tempo, 0, sizeof audio_tempo);
		SDL_UnloadObject(lib);
		fprintf(stderr, "audio tempo: required functions unavailable\n");
	}
}
static int audio_clean_mix(void) {
    const char *opt = getenv("RECOMP_CODBOD_COMBAT_AUDIO");
    return opt && !strcmp(opt, "1") && audio_tempo.create;
}
static void audio_tempo_reset(int k, int enable) {
	if (audio_tempo_port[k]) audio_tempo.destroy(audio_tempo_port[k]);
	audio_tempo_port[k] = enable && audio_tempo.create ? audio_tempo.create(48000, 2) : NULL;
	audio_tempo_queue[k] = 1.0f;
	audio_tempo_speed[k] = audio_clean_mix() ? 1.0f : .96f;
	if (audio_tempo_port[k]) audio_tempo.speed(audio_tempo_port[k], audio_tempo_speed[k]);
}
static unsigned audio_requests[8], audio_short_requests[8], audio_short_bytes[8];
/* Protected by the SDL stream lock, including the get callback. 64 frames
 * at 48 kHz are enough to ramp a starvation edge without looping old audio. */
#define AUDIO_EDGE_FRAMES 64
static struct { short last[2]; int active, have_tail, fade_in; } audio_edge[8];

static int audio_queue_stereo(SDL_AudioStream *stream, int k, short *samples, int frames) {
    SDL_LockAudioStream(stream);
    int left = audio_edge[k].fade_in;
    for (int i = 0; i < frames && left; i++, left--) {
        int gain = AUDIO_EDGE_FRAMES - left + 1;
        for (int ch = 0; ch < 2; ch++) samples[2*i+ch] = samples[2*i+ch] * gain / AUDIO_EDGE_FRAMES;
    }
    int ok = SDL_PutAudioStreamData(stream, samples, frames * 2 * sizeof(short));
    if (ok) {
        audio_edge[k].fade_in = left;
        memcpy(audio_edge[k].last, samples + 2*(frames-1), sizeof audio_edge[k].last);
        audio_edge[k].have_tail = 1;
    }
    SDL_UnlockAudioStream(stream);
    return ok;
}
/* Keep acceptance telemetry off the real-time path except for infrequent
 * snapshots. The original verbose trace is still available for diagnosis. */
static unsigned audio_feed_count[8], audio_unity_count[8];
static int audio_trace_mode;
static void audio_summary(void) {
    for (int k = 0; k < 8; k++) if (audio_feed_count[k])
        fprintf(stderr, "audio summary: port %d blocks %u unity %u requests %u short %u short_bytes %u\n",
            k+1, audio_feed_count[k], audio_unity_count[k],
            __atomic_load_n(&audio_requests[k], __ATOMIC_RELAXED),
            __atomic_load_n(&audio_short_requests[k], __ATOMIC_RELAXED),
            __atomic_load_n(&audio_short_bytes[k], __ATOMIC_RELAXED));
}
static void SDLCALL audio_probe_request(void *userdata, SDL_AudioStream *stream, int additional, int total) {
	(void)stream;
	(void)total;
	const int k = (int)(intptr_t)userdata;
	__atomic_fetch_add(&audio_requests[k], 1, __ATOMIC_RELAXED);
	if (additional > 0) {
		__atomic_fetch_add(&audio_short_requests[k], 1, __ATOMIC_RELAXED);
		__atomic_fetch_add(&audio_short_bytes[k], (unsigned)additional, __ATOMIC_RELAXED);
        if (audio_edge[k].active && audio_edge[k].have_tail) {
            short tail[2*AUDIO_EDGE_FRAMES];
            int frames = 1 + (additional - 1) / 4;
            if (frames > AUDIO_EDGE_FRAMES) frames = AUDIO_EDGE_FRAMES;
            for (int i = 0; i < frames; i++)
                for (int ch = 0; ch < 2; ch++)
                    tail[2*i+ch] = audio_edge[k].last[ch] * (frames-1-i) / frames;
            audio_edge[k].have_tail = 0;
            audio_edge[k].fade_in = AUDIO_EDGE_FRAMES;
            SDL_PutAudioStreamData(stream, tail, frames * 2 * sizeof(short));
        }
	}
}
static int audio_reservoir_mode(void) {
	const char *title = getenv("RECOMP_TITLE");
	const char *enabled = getenv("RECOMP_CODBOD_AUDIO_RESERVOIR");
	return title && !strcmp(title, "PCSB00232") && enabled && !strcmp(enabled, "1");
}
static void audio_match_producer(SDL_AudioStream *stream, int k, uint32_t freq, uint32_t channels, uint32_t samples) {
	const char *enabled = getenv("RECOMP_CODBOD_AUDIO_CLOCK_MATCH");
	const int supported = audio_reservoir_mode() && freq == 48000 && channels == 2 && samples == 512;
	audio_reservoir_port[k] = supported;
	if (supported) pthread_once(&audio_tempo_once, audio_tempo_load);
	audio_tempo_reset(k, supported);
	SDL_LockAudioStream(stream);
    memset(&audio_edge[k], 0, sizeof audio_edge[k]);
    audio_edge[k].active = audio_tempo_port[k] && audio_clean_mix();
    SDL_UnlockAudioStream(stream);
    if (audio_tempo_port[k]) fprintf(stderr, "audio tempo: enabled on playback port %d\n", k + 1);
	const float ratio = enabled && !strcmp(enabled, "1") && supported && !audio_tempo_port[k] ? .96f : 1.0f;
	if (!SDL_SetAudioStreamFrequencyRatio(stream, ratio) && ratio != 1.0f)
		fprintf(stderr, "audio clock match: %s\n", SDL_GetError());
}
static float av_audio_ms[8] = {10, 10, 10, 10, 10, 10, 10, 10};   /* the A/V sync's per-port terms (av_auto_delay) */
static int av_applied[8] = {-1, -1, -1, -1, -1, -1, -1, -1};
float window_master_volume(void) {
	const char *forced = getenv("RECOMP_VOLUME"), *fallback = getenv("RECOMP_DEFAULT_VOLUME");
	const double gain = forced ? atof(forced) : settings_float("volume", fallback ? atof(fallback) : 1.0);
	return !isfinite(gain) || gain < 0 ? 0 : gain > 1 ? 1 : (float)gain;
}
static float applied_volume[8] = {-1, -1, -1, -1, -1, -1, -1, -1};
static void audio_apply_volume(SDL_AudioStream *stream, int port) {
	const float gain = window_master_volume();
	if (gain != applied_volume[port] && SDL_SetAudioStreamGain(stream, gain)) {
		applied_volume[port] = gain;
		if (getenv("RECOMP_SETTINGS_AUDIT")) fprintf(stderr, "    settings: playback port %d gain %.3f\n", port + 1, gain);
	}
}
/* Serialize port creation and pause changes with the overlay's device switch.
 * The stream pointers never change. Queue operations use SDL's stream lock,
 * and neither the audio callback nor a pacing wait takes this mutex. */
static bool detached_pause[8];  /* protected by playback_lock */
static pthread_mutex_t playback_lock = PTHREAD_MUTEX_INITIALIZER;
static char *playback_override;
static const char *playback_name(void) {
	const char *name = playback_override ? playback_override : SDL_getenv("RECOMP_AUDIO_OUTPUT");
	return name ? name : "";
}
void window_audio_output_name(char *out, int size) {
	if (!out || size <= 0) return;
	pthread_mutex_lock(&playback_lock);
	SDL_strlcpy(out, playback_name(), (size_t)size);
	pthread_mutex_unlock(&playback_lock);
}
/* Resolve fresh IDs and reject ambiguous display names just like the launcher. */
static SDL_AudioDeviceID playback_id(const char *output) {
	if (!*output) return SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK;
	int count = 0, matches = 0;
	SDL_AudioDeviceID selected = 0;
	SDL_AudioDeviceID *ids = SDL_GetAudioPlaybackDevices(&count);
	for (int i = 0; ids && i < count; ++i) {
		const char *name = SDL_GetAudioDeviceName(ids[i]);
		if (name && !SDL_strcasecmp(output, name)) {
			++matches;
			if (!strcmp(output, name)) selected = ids[i];
		}
	}
	SDL_free(ids);
	if (matches == 1 && selected) return selected;
	SDL_SetError("%s playback device", matches > 1 ? "ambiguous" : "missing");
	return 0;
}
static SDL_AudioDeviceID open_paused_device(SDL_AudioDeviceID id, const SDL_AudioSpec *want) {
	SDL_AudioDeviceID device = SDL_OpenAudioDevice(id, want);
	if (device && !SDL_PauseAudioDevice(device)) {
		SDL_CloseAudioDevice(device);
		return 0;
	}
	return device;
}
/* SDL_OpenAudioDeviceStream forbids rebinding. Create the same paused
 * logical output explicitly so gain, queued PCM and callbacks stay intact. */
static SDL_AudioStream *open_playback_stream(const SDL_AudioSpec *want) {
	const char *output = playback_name();
	SDL_AudioDeviceID id = playback_id(output);
	SDL_AudioDeviceID device = id ? open_paused_device(id, want) : 0;
	if (!device && *output) {
		fprintf(stderr, "    audio: %s, using default\n", SDL_GetError());
		id = SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK;
		device = open_paused_device(id, want);
	}
	if (!device) {
		fprintf(stderr, "    audio: default playback open failed (%s)\n", SDL_GetError());
		return NULL;
	}
	SDL_AudioStream *s = SDL_CreateAudioStream(want, NULL);
	if (!s || !SDL_BindAudioStream(device, s)) {
		if (s) SDL_DestroyAudioStream(s);
		SDL_CloseAudioDevice(device);
		return NULL;
	}
	if (id != SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK)
		fprintf(stderr, "    audio: selected playback device %u (%s)\n", (unsigned)id, output);
	else {
		if (*output || getenv("RECOMP_SETTINGS_AUDIT")) fprintf(stderr, "    audio: default playback\n");
		/* If the launch endpoint disappeared, follow Auto for this session
		 * without clearing the stored endpoint ID in the profile. */
		if (!nstreams && *output) {
			SDL_free(playback_override);
			playback_override = SDL_strdup("");
		}
	}
	return s;
}
/* Called with playback_lock held. A failed rollback must not poison future
 * selections or leave a recycled stream without a consumer. */
static bool playback_attach(SDL_AudioStream *s, const SDL_AudioSpec *spec, bool paused) {
	SDL_AudioDeviceID id = playback_id(playback_name());
	SDL_AudioDeviceID device = id ? open_paused_device(id, spec) : 0;
	if (!device && id != SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK)
		device = open_paused_device(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, spec);
	if (!device) return false;
	if (SDL_BindAudioStream(device, s)) {
		if (paused || SDL_ResumeAudioDevice(device)) return true;
		SDL_UnbindAudioStream(s);
	}
	SDL_CloseAudioDevice(device);
	return false;
}
int window_select_audio_output(const char *name) {
	char *requested = name ? SDL_strdup(name) : NULL;
	if (!requested) return 0;
	int ok = 0, moved = 0;
	SDL_AudioDeviceID old[8], next[8] = {0};
	bool paused[8];
	SDL_AudioSpec spec[8];
	pthread_mutex_lock(&playback_lock);
	if (!SDL_WasInit(SDL_INIT_AUDIO) && !SDL_InitSubSystem(SDL_INIT_AUDIO)) goto done;
	SDL_AudioDeviceID id = playback_id(requested);
	if (!id) goto done;
	/* Open every replacement before touching a single live binding. Probe
	 * the endpoint even if the guest hasn't opened its first port yet. */
	if (!nstreams) {
		next[0] = open_paused_device(id, NULL);
		if (!next[0]) goto done;
	}
	for (int i = 0; i < nstreams; ++i) {
		old[i] = SDL_GetAudioStreamDevice(streams[i]);
		if (!SDL_GetAudioStreamFormat(streams[i], &spec[i], NULL)) goto done;
		paused[i] = old[i] ? SDL_AudioDevicePaused(old[i]) : sfree[i] || detached_pause[i];
		next[i] = open_paused_device(id, &spec[i]);
		if (!next[i]) goto done;
	}
	for (int i = 0; i < nstreams; ++i) {
		if (old[i]) SDL_UnbindAudioStream(streams[i]);
		++moved;
		if (!SDL_BindAudioStream(next[i], streams[i])) goto rollback;
	}
	for (int i = 0; i < nstreams; ++i)
		if (!paused[i] && !SDL_ResumeAudioDevice(next[i])) goto rollback;
	for (int i = 0; i < nstreams; ++i) {
		if (old[i]) SDL_CloseAudioDevice(old[i]);
		next[i] = 0;
	}
	SDL_free(playback_override);
	playback_override = requested;
	requested = NULL;
	ok = 1;
	fprintf(stderr, "    audio: switched playback to %s (%d ports)\n", *playback_override ? playback_override : "default", nstreams);
	goto done;
rollback:
	while (moved) {
		int i = --moved;
		SDL_UnbindAudioStream(streams[i]);
		if (old[i] && SDL_BindAudioStream(old[i], streams[i])) continue;
		if (old[i]) SDL_CloseAudioDevice(old[i]);
		detached_pause[i] = paused[i];
		if (!playback_attach(streams[i], &spec[i], paused[i])) {
			SDL_ClearAudioStream(streams[i]);
			fprintf(stderr, "    audio: playback rollback failed for port %d (%s)\n", i + 1, SDL_GetError());
		}
	}
done:
	if (!ok) fprintf(stderr, "    audio: playback change failed (%s)\n", SDL_GetError());
	for (int i = 0; i < 8; ++i) if (next[i]) SDL_CloseAudioDevice(next[i]);
	pthread_mutex_unlock(&playback_lock);
	SDL_free(requested);
	return ok;
}

static int audio_open_locked(uint32_t freq, uint32_t channels, uint32_t samples) {
	if (!active) return 0;
	if (!SDL_WasInit(SDL_INIT_AUDIO) && !SDL_InitSubSystem(SDL_INIT_AUDIO)) return 0;
	SDL_AudioSpec want = {SDL_AUDIO_S16, (int)channels, (int)freq};
	/* a released port's stream first: the new port's format, nothing queued, its A/V terms started over */
	for (int k = 0; k < nstreams; k++) if (sfree[k] && SDL_SetAudioStreamFormat(streams[k], &want, 0)) {
		if (!SDL_GetAudioStreamDevice(streams[k]) && !playback_attach(streams[k], &want, true)) continue;
		SDL_ClearAudioStream(streams[k]);
		audio_match_producer(streams[k], k, freq, channels, samples);
		audio_primed[k] = 0;
		afreq[k] = freq; achan[k] = channels; av_audio_ms[k] = 10; av_applied[k] = -1;
		audio_apply_volume(streams[k], k);
		if (!audio_reservoir_port[k] && !SDL_ResumeAudioStreamDevice(streams[k])) {
			SDL_AudioDeviceID device = SDL_GetAudioStreamDevice(streams[k]);
			SDL_UnbindAudioStream(streams[k]);
			if (device) SDL_CloseAudioDevice(device);
			audio_tempo_reset(k, 0);
			continue;
		}
		sfree[k] = 0;
		return k + 1;
	}
	if (nstreams >= 8) return 0;
	/* the device's own buffer, in sample frames (before the first stream opens it): small, so what the
	 * game hears as "played" is close to what the speakers play (RECOMP_AUDIO_FRAMES overrides) */
	if (!nstreams && !audio_trace_mode) {
        const char *trace = getenv("RECOMP_AUDIO_PADDING_TRACE");
        audio_trace_mode = !trace ? 0 : !strcmp(trace, "summary") ? 2 : 1;
        if (audio_trace_mode == 2) atexit(audio_summary);
    }
    if (!nstreams) SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, getenv("RECOMP_AUDIO_FRAMES") ? getenv("RECOMP_AUDIO_FRAMES") : "256");
	SDL_AudioStream *s = open_playback_stream(&want);
	if (!s) return 0;
	applied_volume[nstreams] = -1;
	audio_apply_volume(s, nstreams);
	if (audio_reservoir_mode()) audio_match_producer(s, nstreams, freq, channels, samples);
	if (audio_edge[nstreams].active || getenv("RECOMP_AUDIO_PADDING_TRACE"))
		SDL_SetAudioStreamGetCallback(s, audio_probe_request, (void *)(intptr_t)nstreams);
	if (!audio_reservoir_port[nstreams] && !SDL_ResumeAudioStreamDevice(s)) {
		SDL_AudioDeviceID device = SDL_GetAudioStreamDevice(s);
		SDL_DestroyAudioStream(s);
		if (device) SDL_CloseAudioDevice(device);
		return 0;
	}
	streams[nstreams] = s; afreq[nstreams] = freq; achan[nstreams] = channels;
	return ++nstreams;   /* 1-based handle; 0 means "failed to open" to callers */
}
int audio_open(uint32_t freq, uint32_t channels, uint32_t samples) {
	pthread_mutex_lock(&playback_lock);
	int dev = audio_open_locked(freq, channels, samples);
	pthread_mutex_unlock(&playback_lock);
	return dev;
}
/* the port was released (sceAudioOutReleasePort): what it still held is dropped, and its stream waits for the next open */
void audio_close(int dev) {
	pthread_mutex_lock(&playback_lock);
	if (dev >= 1 && dev <= nstreams) {
		if (audio_reservoir_port[dev - 1]) SDL_PauseAudioStreamDevice(streams[dev - 1]);
		SDL_ClearAudioStream(streams[dev - 1]);
		audio_tempo_reset(dev - 1, 0);
		sfree[dev - 1] = 1;
	}
	pthread_mutex_unlock(&playback_lock);
}
static int av_extra_bytes(int k) { return av_applied[k] > 0 ? (int)((uint64_t)av_applied[k] * afreq[k] / 1000) * (int)achan[k] * 2 : 0; }
/* the bytes the game handed over that haven't played yet (sceAudioOutGetRestSample): the queue less the A/V delay this side
 * holds, which the game's own timing never sees (audio_output) */
int audio_rest_bytes(int dev) {
	if (dev < 1 || dev > nstreams || sfree[dev - 1]) return 0;
	int q = SDL_GetAudioStreamQueued(streams[dev - 1]) - av_extra_bytes(dev - 1);
	return q > 0 ? q : 0;
}
/* ---- automatic A/V sync: the audio held back so that sound and picture of one moment of game time come
 * out together, from measured terms (no per-game or per-frame-rate tuning):
 *   picture: the game's update -> its flip (about one flip interval, display.c) + the flip -> this
 *            window's submit (measured in the present loop) + the compositor and scan-out (1.5 display
 *            refreshes, the one estimated term)
 *   sound:   each port's own queue ahead of the new buffer + the device buffer (measured per buffer)
 * delay = picture - sound + a small bias toward late sound (people notice sound early ~3x sooner than
 * late; RECOMP_AV_BIAS_MS, default 10) + "audio_sync_trim_ms" (-100..100, settings.ini only, per game). Uncharted's cutscene dialogue ran ~47 ms ahead of the mouths with
 * none, and the right fixed value moved with the frame rate (2026-10-09). */
static volatile float av_video_ms = 25.0f;   /* flip -> submit + compositor, averaged (the present loop) */
int window_audio_auto_delay_ms(void) { return av_applied[0] < 0 ? 0 : av_applied[0]; }
static int av_auto_delay(int port) {
	extern float display_frame_period_ms(void);
	static float bias = -1; if (bias < 0) bias = getenv("RECOMP_AV_BIAS_MS") ? (float)atof(getenv("RECOMP_AV_BIAS_MS")) : 10.0f;
	float trim = (float)settings_int("audio_sync_trim_ms", 0);   /* settings.ini's fine-tune: the constant part no measurement covers (compositor, speakers, a game's pipeline depth) */
	float target = display_frame_period_ms() + av_video_ms - av_audio_ms[port] + bias + trim;
	if (target < 0) target = 0; if (target > 300) target = 300;
	static float last_trim[8] = {-1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f, -1e9f};
	int moved = trim != last_trim[port]; last_trim[port] = trim;   /* the fine-tune moved: apply it at once, whatever the size */
	if (moved || av_applied[port] < 0 || target - (float)av_applied[port] > 5 || (float)av_applied[port] - target > 5) av_applied[port] = (int)(target + 0.5f);   /* else 5 ms hysteresis: each change is a small skip */
	return av_applied[port];
}
/* Do not hold playback_lock while waiting for the consumer. Reset the
 * deadline whenever playback progresses, including on slow devices. */
static void audio_wait_below(SDL_AudioStream *s, int limit) {
	int queued = SDL_GetAudioStreamQueued(s);
	if (queued <= limit) return;
	int blocked = sched_block_begin();
	uint64_t last = SDL_GetTicks();
	while (queued > limit && !overlay_game_paused()) {
		SDL_Delay(1);
		int next = SDL_GetAudioStreamQueued(s);
		if (next < queued) last = SDL_GetTicks();
		else if (SDL_GetTicks() - last >= 500) {
			SDL_ClearAudioStream(s);
			break;
		}
		queued = next;
	}
	if (blocked) sched_block_end();
}
static void audio_silent_period(int k, uint32_t bytes) {
	uint64_t rate = (uint64_t)afreq[k] * achan[k] * 2;
	int blocked = sched_block_begin();
	SDL_Delay(rate ? (uint32_t)(((uint64_t)bytes * 1000 + rate - 1) / rate) : 1);
	if (blocked) sched_block_end();
}
void audio_output(int dev, const void *buf, uint32_t bytes) {
	if (dev < 1 || dev > nstreams || sfree[dev - 1]) return;
	SDL_AudioStream *s = streams[dev - 1];
	const int reservoir = audio_reservoir_port[dev - 1];
	/* the overlay is open, or the menu bar's Game > Pause is on: the game is paused (display.c's vblank
	 * wait parks it; see that file's comment), but a buffer already queued before the pause would
	 * otherwise keep playing out -- drop this one and clear what's left so the pause is silent at
	 * once, not a fraction of a second late */
	if (overlay_game_paused()) {
		if (reservoir) {
			pthread_mutex_lock(&playback_lock);
			if (!SDL_GetAudioStreamDevice(s)) detached_pause[dev - 1] = true;
			SDL_PauseAudioStreamDevice(s);
			pthread_mutex_unlock(&playback_lock);
		}
		SDL_ClearAudioStream(s);
		if (audio_tempo_port[dev - 1]) audio_tempo_reset(dev - 1, 1);
		audio_primed[dev - 1] = 0;
		/* and the game's audio thread waits the pause out with the rest of the game. Returned to at once, it ran its
		 * sound system flat out for as long as the menu stayed open -- every voice and stream played on to its end
		 * unheard (Killzone: three times real time over a session with menu visits; after them its streamed ambience
		 * and dialogue had run dry or out of step) */
		int b = sched_block_begin();
		while (overlay_game_paused()) SDL_Delay(5);
		if (b) sched_block_end();
		return;
	}
	if (!SDL_GetAudioStreamDevice(s)) {
		pthread_mutex_lock(&playback_lock);
		bool detached = !SDL_GetAudioStreamDevice(s);
		pthread_mutex_unlock(&playback_lock);
		if (detached) {
			audio_silent_period(dev - 1, bytes);
			return;
		}
	}
	/* metrics.c's audio stats: a port that already held less than one buffer's worth when this
	 * one arrives was about to run (or just ran) dry -- the best this path can tell about an
	 * underrun without deeper SDL hooks, counted cumulatively across the run */
	static uint32_t underruns;
	if (!reservoir && SDL_GetAudioStreamQueued(s) < (int)bytes) underruns++;
	/* the master volume (settings "volume" 0..1, the menu's slider; RECOMP_VOLUME wins): the port's
	 * gain, set when it changes */
	audio_apply_volume(s, dev - 1);
	if (reservoir) {
		const int k = dev - 1, bytes_per_frame = (int)achan[k] * 2;
		/* The 60 FPS preview exposed longer producer stalls. Reserve more
		 * real PCM for that mode without adding the same delay at 30 FPS. */
		int default_ms = 70;
		if (audio_tempo_port[k]) {
            const int fast = settings_codbod_frame_rate() == 60;
            default_ms = audio_clean_mix() ? (fast ? 160 : 120) : (fast ? 150 : 105);
        }
		const int ms = clampi(settings_int("codbod_audio_reserve_ms", default_ms), 40, 160);
		const int reserve = (int)(afreq[k] * (unsigned)ms / 1000) * bytes_per_frame;
		const int queued = SDL_GetAudioStreamQueued(s);
		/* A short read already lost time. Pausing here would turn it into
		 * a second full pre-roll gap. Resume normal feeding immediately. */
		if (queued == 0 && audio_primed[k]) underruns++;
		if (audio_tempo_port[k]) {
			if (audio_primed[k]) {
				/* Smooth the bursts emitted by Sonic before correcting sustained queue drift. */
				const float fill = (float)queued / (float)reserve;
				audio_tempo_queue[k] += (fill - audio_tempo_queue[k]) * .075f;
				float speed = .96f + (audio_tempo_queue[k] - .85f) * .16f;
				if (speed < .88f) speed = .88f;
				if (audio_clean_mix()) {
                    /* Full queues can play the original samples directly. Only stretch
                     * when the actual producer falls behind the real device clock. */
                    speed = 1.0f - .22f * fmaxf(0.0f, .93f - audio_tempo_queue[k]);
                    if (speed < .88f) speed = .88f;
                } else if (speed > .98f) speed = .98f;
				if (fabsf(speed - audio_tempo_speed[k]) >= .002f || (speed == 1.0f && audio_tempo_speed[k] != 1.0f)) {
					audio_tempo_speed[k] = speed;
					audio_tempo.speed(audio_tempo_port[k], speed);
				}
			}
			short block[2048];
			if (!audio_tempo.write(audio_tempo_port[k], buf, (int)(bytes / bytes_per_frame))) return;
			for (int n; (n = audio_tempo.read(audio_tempo_port[k], block, 1024)) > 0;)
				if (!(audio_edge[k].active ? audio_queue_stereo(s, k, block, n) : SDL_PutAudioStreamData(s, block, n * bytes_per_frame))) return;
		} else if (!SDL_PutAudioStreamData(s, buf, (int)bytes)) return;
		if (audio_trace_mode == 2) {
            audio_feed_count[k]++;
            audio_unity_count[k] += audio_tempo_speed[k] == 1.0f;
        }
        if (audio_trace_mode == 1 || (audio_trace_mode == 2 && audio_feed_count[k] % 256 == 0)) {
			fprintf(stderr, "    audio padding: frame %llu port %d rate %u channels %u mode 2 pcm %u zero 0 queue %d requests %u short %u short_bytes %u tempo %.4f\n",
				(unsigned long long)display_frames(), dev, afreq[k], achan[k], bytes, queued,
				__atomic_load_n(&audio_requests[k], __ATOMIC_RELAXED),
				__atomic_load_n(&audio_short_requests[k], __ATOMIC_RELAXED),
				__atomic_load_n(&audio_short_bytes[k], __ATOMIC_RELAXED), audio_tempo_speed[k]);
		}
		const int after = SDL_GetAudioStreamQueued(s);
		if (!audio_primed[k] && after >= reserve) {
			pthread_mutex_lock(&playback_lock);
			audio_primed[k] = SDL_ResumeAudioStreamDevice(s);
			pthread_mutex_unlock(&playback_lock);
		}
		if (!audio_primed[k] && after >= reserve) {
			SDL_ClearAudioStream(s);
			audio_silent_period(k, (uint32_t)after);
			return;
		}
		if (audio_primed[k] && after > reserve + (int)bytes)
			audio_wait_below(s, reserve + (int)bytes);
		metrics_set_audio((uint32_t)(after > 0 ? after : 0) * 1000 / (afreq[k] * bytes_per_frame), (uint32_t)nstreams, underruns);
		return;
	}
	/* the audio delay: av_auto_delay's measured A/V sync (plus settings.ini's "audio_sync_trim_ms" fine-tune),
	 * that much audio held in the port's queue beyond the pacing depth, so everything the game hands over
	 * reaches the speakers that much later while the game's own timing (the buffers it has handed over)
	 * is unchanged. The queue is topped up with silence when it holds less (the delay rose, or the port
	 * ran dry); a lower delay drains through the pacing wait below. (A fixed delay, settings
	 * "audio_delay_ms" / RECOMP_AUDIO_DELAY_MS, was removed 2026-10-15: the dialogue running ahead of the
	 * lips it was set to hide was NGS reporting a stereo voice's samples at half the hardware's count --
	 * ngs.c h_voice_state -- and a fixed number went stale with every fix.) */
	static int codbod = -1, trace_audio = -1;
	if (codbod < 0) {
		const char *title = getenv("RECOMP_TITLE");
		codbod = title && strcmp(title, "PCSB00232") == 0;
		trace_audio = getenv("RECOMP_AUDIO_PADDING_TRACE") != NULL;
	}
	const char *audio_policy = codbod ? getenv("RECOMP_CODBOD_AUDIO_CONTINUOUS") : NULL;
	const int continuous = codbod && (audio_policy ? strcmp(audio_policy, "1") == 0 : settings_int("codbod_audio_continuous", 0));
	int extra = 0, padded = 0, observed_queue = 0;
	{	int frame = (int)achan[dev - 1] * 2, q = SDL_GetAudioStreamQueued(s);
		observed_queue = q;
		static int dev_frames = -1; if (dev_frames < 0) dev_frames = getenv("RECOMP_AUDIO_FRAMES") ? atoi(getenv("RECOMP_AUDIO_FRAMES")) : 256;
		{	/* this port's own latency for the new buffer, our delay excluded (av_auto_delay) */
			float bpms = (float)afreq[dev - 1] / 1000.0f * (float)frame, held = av_applied[dev - 1] > 0 ? (float)av_applied[dev - 1] * bpms : 0;
			float lat = ((float)q - held) / bpms; if (lat < 0) lat = 0;
			lat += (float)dev_frames * 1000.0f / (float)afreq[dev - 1];
			av_audio_ms[dev - 1] += (lat - av_audio_ms[dev - 1]) * 0.05f;
		}
		int dms = av_auto_delay(dev - 1);
		extra = (int)((uint64_t)dms * afreq[dev - 1] / 1000) * frame;
		/* Do not turn queue jitter into gaps between already ordered PCM blocks. */
		if (extra && q >= 0 && q < extra && (!continuous || !audio_primed[dev - 1] || q == 0)) {
			static const uint8_t zero[8192];
			for (int pad = (extra - q) / frame * frame; pad > 0;) {
				int n = pad < (int)sizeof zero ? pad : (int)sizeof zero;
				if (!SDL_PutAudioStreamData(s, zero, n)) break;
				padded += n;
				pad -= n;
			}
		}
	}
	if (SDL_PutAudioStreamData(s, buf, (int)bytes)) audio_primed[dev - 1] = 1;
	if (trace_audio) {
		const int k = dev - 1;
		fprintf(stderr, "    audio padding: frame %llu port %d rate %u channels %u mode %d pcm %u zero %d queue %d requests %u short %u short_bytes %u\n",
			(unsigned long long)display_frames(), dev, afreq[k], achan[k], continuous, bytes, padded, observed_queue,
			__atomic_load_n(&audio_requests[k], __ATOMIC_RELAXED),
			__atomic_load_n(&audio_short_requests[k], __ATOMIC_RELAXED),
			__atomic_load_n(&audio_short_bytes[k], __ATOMIC_RELAXED));
	}
	{	uint32_t ms = 0;
		for (int i = 0; i < nstreams; i++) { int q = SDL_GetAudioStreamQueued(streams[i]); uint32_t bps = achan[i] * 2 * (afreq[i] / 1000); if (bps) ms += (uint32_t)q / bps; }
		metrics_set_audio(ms, (uint32_t)nstreams, underruns);
	}
	/* pacing: the call returns once at most `depth` buffers wait behind the one playing -- the Vita's
	 * output is double-buffered (one pending), and a game times its cutscenes by the buffers it has
	 * handed over. Three (until 2026-10-09) put Uncharted's dialogue port (1024-sample buffers) up to
	 * ~85 ms behind the lips. settings "audio_buffers" 1..4 (default 1; RECOMP_AUDIO_QUEUE wins): more if
	 * a slow machine crackles. The pacing sleep gives the guest thread's run slot up (RECOMP_SCHED). */
	static int depth = -1;
	if (depth < 0) { depth = getenv("RECOMP_AUDIO_QUEUE") ? atoi(getenv("RECOMP_AUDIO_QUEUE")) : settings_int("audio_buffers", 1); if (depth < 1) depth = 1; if (depth > 4) depth = 4; }
	audio_wait_below(s, depth * (int)bytes + extra);
}

/* frame generation (runtime/gfx/framegen): a game drawing fewer frames than the display refreshes has each frame shown
 * for n refreshes; all but the last of them show frames made between it and the one before (t = 1/n, 2/n, ...), so the
 * motion steps every refresh. n: the median of the last 8 gaps between new frames, in refreshes (2 for a 30 fps game on
 * 60 Hz, 4 on 120 Hz; 1, nothing to make, at the display's own rate). The made frames come first, so the picture is
 * (n-1)/n of a game frame later than without: the price of the smoothness. A late game frame: the newest stays up. */
static int fg_late;   /* refreshes a new game frame waits behind the made ones (the A/V sync's picture term counts them) */
extern void gfx_gpu_frame_gen_vectors(int on);
/* mv, mw x mh: the game's motion for src when it is fresh (the renderer's motion pass, window_frame_vectors), or 0 */
static SDL_GPUTexture *frame_gen(SDL_GPUCommandBuffer *cmd, SDL_GPUTexture *src, uint32_t w, uint32_t h, uint32_t levels, int fresh, SDL_GPUTexture *mv, uint32_t mw, uint32_t mh) {
	static int on, since, gaps[8], ngap, phase, n = 1;
	static int log = -1; static unsigned made, frames, moved; static uint64_t t_log;   /* counted each second (RECOMP_FRAME_GEN_LOG=1 logs them) */
	if (log < 0) log = getenv("RECOMP_FRAME_GEN_LOG") != 0;
	if (!fg_wanted()) { if (on) { fg_forget(); on = 0; metrics_set_frame_gen(0); gfx_gpu_frame_gen_vectors(0); } fg_late = 0; return src; }
	if (!on) { fg_forget(); on = 1; ngap = 0; since = 0; phase = 0; n = 1; }
	gfx_gpu_frame_gen_vectors(fg_game_motion());   /* (the renderer's motion pass runs while frame generation takes its vectors) */
	since++;
	if (fresh) {
		gaps[ngap++ % 8] = since; since = 0;
		int k = ngap < 8 ? ngap : 8, s[8];
		memcpy(s, gaps, sizeof s);
		for (int i = 1; i < k; i++) for (int j = i; j > 0 && s[j - 1] > s[j]; j--) { int x = s[j]; s[j] = s[j - 1]; s[j - 1] = x; }
		n = s[k / 2]; if (n < 1) n = 1; if (n > 4) n = 4;
		fg_vectors(fg_game_motion() ? mv : 0, mw, mh, 0); if (mv && fg_game_motion()) moved++;
		fg_frame(gpu, cmd, src, w, h, levels);
		phase = 0; frames++;
	}
	fg_late = n >= 2 ? n - 1 : 0;
	if (now_us() - t_log > 1000000) {   /* each second: the frames shown, for the fps counters (metrics.c), and RECOMP_FRAME_GEN_LOG=1's cadence */
		metrics_set_frame_gen(made ? frames + made : 0);
		if (log) fprintf(stderr, "    framegen: every game frame shown for %d refreshes, %u game frames (%u with the game's motion) and %u made in the last second\n", n, frames, moved, made);
		made = frames = moved = 0; t_log = now_us();
	}
	if (n < 2 || phase >= n - 1) return src;
	SDL_GPUTexture *g = fg_make(gpu, cmd, (float)(phase + 1) / (float)n);
	phase++;
	if (g) made++;
	return g ? g : src;
}

/* the GPU backend's frame: blitted (on the game thread) into one of three RGBA8 textures here, the
 * present loop shows the latest; three so the one being written is never the one being shown */
static SDL_GPUTexture *gtex[3]; static uint32_t gtw[3], gth[3]; static int gidx = -1, gshow = -1, gnew;
static uint32_t gqol[3];
static int wash_history_ready;
static int wash_history_annotated;
static uint32_t gtl[3];   /* each one's mip levels (window_present_gpu: more than one when it is over twice the window's size) */
/* each slot's motion for frame generation (gfx_gpu.c's fgv_snapshot, through window_frame_vectors): the renderer's RG16F
 * vectors, gmw x gmh of them covering the frame; ghv 0: none came with it */
static SDL_GPUTexture *gmv[3]; static uint32_t gmvw[3], gmvh[3], gmw[3], gmh[3]; static int ghv[3];
static SDL_GPUTexture *pend_mv; static uint32_t pend_w, pend_h, pend_rw, pend_rh;   /* window_frame_vectors' for the next window_present_gpu (the same thread) */
void window_frame_vectors(void *mv, uint32_t w, uint32_t h, uint32_t rw, uint32_t rh) { pend_mv = mv; pend_w = w; pend_h = h; pend_rw = rw; pend_rh = rh; }
void window_pixel_size(uint32_t *w, uint32_t *h) { *w = win_pw; *h = win_ph; }
static uint64_t gready_us[3];   /* when each was handed over (the game's flip, as the GPU backend presents it): RECOMP_LATENCY_LOG */
static float gairbase_weight[3];
static int gfine_edge_aa[3];   /* AA policy must match the queued GPU image. */
static int frames_in_flight = 2;
/* the overlay needs real pixels to blend against, and the GPU-rendered path's frame never otherwise
 * touches the CPU; these two transfer buffers (one each direction -- SDL_GPU's usage hint may pick
 * different memory for them, so one buffer doesn't stand in for both) round-trip it through the
 * composite only while the overlay is actually on. ensure_osd_rt resizes both together. */
static SDL_GPUTransferBuffer *osd_dl, *osd_ul; static uint32_t osd_rtw, osd_rth;
static int ensure_osd_rt(uint32_t w, uint32_t h) {
	if (osd_dl && osd_ul && osd_rtw == w && osd_rth == h) return 1;
	if (osd_dl) SDL_ReleaseGPUTransferBuffer(gpu, osd_dl);
	if (osd_ul) SDL_ReleaseGPUTransferBuffer(gpu, osd_ul);
	SDL_GPUTransferBufferCreateInfo dci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = 4 * w * h };
	SDL_GPUTransferBufferCreateInfo uci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = 4 * w * h };
	osd_dl = SDL_CreateGPUTransferBuffer(gpu, &dci); osd_ul = SDL_CreateGPUTransferBuffer(gpu, &uci);
	osd_rtw = w; osd_rth = h;
	return osd_dl && osd_ul;
}
/* the overlay onto a GPU-rendered frame: download `src`, composite on the CPU, upload into `dst`
 * (1 done, 0 if any step failed: the caller blits the plain frame instead) */
static int osd_round_trip(SDL_GPUTexture *src, SDL_GPUTexture *dst, uint32_t w, uint32_t h, uint32_t levels) {
	SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu);
	if (!cmd) return 0;
	SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
	SDL_GPUTextureRegion sr = { .texture = src, .w = w, .h = h, .d = 1 };
	SDL_GPUTextureTransferInfo dt = { .transfer_buffer = osd_dl, .pixels_per_row = w, .rows_per_layer = h };
	SDL_DownloadFromGPUTexture(cp, &sr, &dt);
	SDL_EndGPUCopyPass(cp);
	SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
	if (!fence) return 0;
	const bool ready = SDL_WaitForGPUFences(gpu, true, &fence, 1);
	SDL_ReleaseGPUFence(gpu, fence);
	if (!ready) return 0;
	void *dl = SDL_MapGPUTransferBuffer(gpu, osd_dl, false);
	void *ul = dl ? SDL_MapGPUTransferBuffer(gpu, osd_ul, true) : 0;
	if (ul) { memcpy(ul, dl, 4u * w * h); metrics_osd_composite((uint8_t *)ul, w, w, h); SDL_UnmapGPUTransferBuffer(gpu, osd_ul); }
	if (dl) SDL_UnmapGPUTransferBuffer(gpu, osd_dl);
	SDL_GPUCommandBuffer *cmd2 = ul ? SDL_AcquireGPUCommandBuffer(gpu) : 0;
	if (!cmd2) return 0;
	SDL_GPUCopyPass *up = SDL_BeginGPUCopyPass(cmd2);
	SDL_GPUTextureTransferInfo si = { .transfer_buffer = osd_ul, .pixels_per_row = w, .rows_per_layer = h };
	SDL_GPUTextureRegion dr = { .texture = dst, .w = w, .h = h, .d = 1 };
	SDL_UploadToGPUTexture(up, &si, &dr, true);
	SDL_EndGPUCopyPass(up);
	if (levels > 1) SDL_GenerateMipmapsForGPUTexture(cmd2, dst);
	return SDL_SubmitGPUCommandBuffer(cmd2);
}
static int osd_cpu(void) { static int v = -1; if (v < 0) v = getenv("RECOMP_OSD_CPU") != 0; return v; }   /* RECOMP_OSD_CPU=1: the overlay composited into the frame's pixels on the CPU, as before the ImGui HUD */
static int codbod_wash_enabled(void) {
	static int enabled = -1;
	if (enabled < 0) {
		const char *title = getenv("RECOMP_TITLE"), *mode = getenv("RECOMP_CODBOD_WASH");
		enabled = title && !strcmp(title, "PCSB00232") && mode && !strcmp(mode, "1");
	}
	return enabled;
}
void window_present_gpu(void *src, uint32_t w, uint32_t h, int raw, int combat_effect) {
	if (!active || !gpu || !w || !h || w > 16384 || h > 16384) return;
	pthread_mutex_lock(&lock);
	int published = 0;
	int annotated = 0;
	int n = (gidx + 1) % 3; if (n == gshow) n = (n + 1) % 3;
	/* a frame over twice the window's size (render scale 4x and up on most displays) carries mip levels,
	 * so the present loop can blit from the level just above the window's size: a linear blit across a
	 * bigger ratio samples only some of the pixels -- the extra resolution came out as shimmer instead of
	 * supersampling */
	uint32_t levels = 1;
	if (win_pw && win_ph) while (levels < 6 && (w >> levels) >= win_pw && (h >> levels) >= win_ph) levels++;
	if (gtex[n] && (gtw[n] != w || gth[n] != h || gtl[n] != levels)) { SDL_ReleaseGPUTexture(gpu, gtex[n]); gtex[n] = 0; }
	if (!gtex[n]) {
		SDL_GPUTextureCreateInfo ci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM, .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
			.width = w, .height = h, .layer_count_or_depth = 1, .num_levels = levels, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
		gtex[n] = SDL_CreateGPUTexture(gpu, &ci); gtw[n] = w; gth[n] = h; gtl[n] = levels;
	}
	/* the overlay is off here by default (RECOMP_OSD=0, metrics.c's own comment says why): without
	 * a blending shader of its own in gfx_gpu.c (not written yet), the only way to blend a
	 * translucent overlay onto a frame that's already a GPU texture is to round-trip it through the
	 * CPU -- download `src`, composite, re-upload into gtex[n] below -- with a GPU fence wait to
	 * make the download safe to read. That's a real per-frame stall, only worth paying when someone
	 * actually asked to see the overlay (F1 or RECOMP_OSD=1|2); otherwise this falls through to the
	 * plain same-GPU blit at the bottom, unchanged from before this feature existed. */
	/* ... which is why, with the ImGui overlay up (overlay_draws_hud: every windowed run), the lines are
	 * now drawn by ImGui into the swapchain in the present loop below, beside the touch markers
	 * (overlay_marks), and this round trip isn't taken: the overlay on, the frame no longer costs a GPU
	 * sync. Our test setup had osd=2 on at render scale 2: 8 MB down, 8 MB up and the frame's whole
	 * GPU time waited for, every frame. RECOMP_OSD_CPU=1: the composite below, as before. */
	int osd = gtex[n] && metrics_osd_level() > 0 && !(overlay_draws_hud() && !osd_cpu()) && ensure_osd_rt(w, h);
	if (osd) {
		/* the round trip waits on the GPU: not under the lock the present loop takes every
		 * iteration. Only this thread (gfx_gpu_present, under the renderer's lock) uses the
		 * transfer buffers, and slot n can't be shown until it's published below. */
		SDL_GPUTexture *dst = gtex[n];
		pthread_mutex_unlock(&lock);
		int done = osd_round_trip(src, dst, w, h, levels);
		pthread_mutex_lock(&lock);
		if (done) { gidx = n; gnew = 1; new_frame = 0; gready_us[n] = now_us(); ghv[n] = 0; pend_mv = 0; published = 1; } else osd = 0;
	}
	if (!osd) {
		SDL_GPUCommandBuffer *cmd = gtex[n] ? SDL_AcquireGPUCommandBuffer(gpu) : 0;
        const int wash = codbod_wash_enabled();
        static int trace_combat_present = -1;
        if (trace_combat_present < 0) trace_combat_present = getenv("RECOMP_TRACE_COMBAT_PRESENT") != NULL;
        if (trace_combat_present && wash && combat_effect) SDL_Log("combat effect present");
        static int bounded_history = -1;
        if (bounded_history < 0) {
            const char *limit = getenv("RECOMP_CODBOD_WASH_LIMIT");
            bounded_history = limit && !strcmp(limit, "1");
        }
        const uint32_t history_mode = bounded_history ? 1u + (uint32_t)wash_history_annotated : 0;
        extern int post_wash_history(SDL_GPUDevice *, SDL_GPUCommandBuffer *, SDL_GPUTexture *, SDL_GPUTexture *, SDL_GPUTexture *, uint32_t, uint32_t, int, uint32_t);
        if (cmd && wash && combat_effect && wash_history_ready && gidx >= 0 && gidx != n && gtw[gidx] == w && gth[gidx] == h &&
            post_wash_history(gpu, cmd, src, gtex[gidx], gtex[n], w, h, raw, history_mode)) {
            annotated = bounded_history;
        }
        else if (cmd && raw) {
			/* raw: an sRGB frame (Killzone's). A blit would decode it on the way into this plain texture; a copy moves
			 * the bytes as they are, which is what the display scans out. Metal copies only between identical formats:
			 * there post.c's pass reads the frame and encodes it back (byte for byte) */
			extern int post_srgb_raw(SDL_GPUDevice *, SDL_GPUCommandBuffer *, SDL_GPUTexture *, SDL_GPUTexture *, uint32_t, uint32_t);
			const char *dv = SDL_GetGPUDeviceDriver(gpu);
			if (!(dv && !strcmp(dv, "vulkan")) && post_srgb_raw(gpu, cmd, src, gtex[n], w, h)) {}
			else {
				SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
				SDL_GPUTextureLocation s = { .texture = src }, d = { .texture = gtex[n] };
				SDL_CopyGPUTextureToTexture(cp, &s, &d, w, h, 1, false);
				SDL_EndGPUCopyPass(cp);
			}
		} else if (cmd) {
			SDL_GPUBlitInfo blit = { .source = { .texture = src, .w = w, .h = h }, .destination = { .texture = gtex[n], .w = w, .h = h }, .load_op = SDL_GPU_LOADOP_DONT_CARE, .filter = SDL_GPU_FILTER_NEAREST };
			SDL_BlitGPUTexture(cmd, &blit);
		}
		ghv[n] = 0;
		if (cmd && pend_mv) {   /* the frame's motion beside it (frame_gen) */
			if (gmv[n] && (gmvw[n] != pend_w || gmvh[n] != pend_h)) { SDL_ReleaseGPUTexture(gpu, gmv[n]); gmv[n] = 0; }
			if (!gmv[n]) {
				SDL_GPUTextureCreateInfo mci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R16G16_FLOAT, .usage = SDL_GPU_TEXTUREUSAGE_SAMPLER,
					.width = pend_w, .height = pend_h, .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
				gmv[n] = SDL_CreateGPUTexture(gpu, &mci); gmvw[n] = pend_w; gmvh[n] = pend_h;
			}
			if (gmv[n]) {
				SDL_GPUCopyPass *mcp = SDL_BeginGPUCopyPass(cmd);
				SDL_GPUTextureLocation ms = { .texture = (SDL_GPUTexture *)pend_mv }, md = { .texture = gmv[n] };
				SDL_CopyGPUTextureToTexture(mcp, &ms, &md, pend_w, pend_h, 1, false);
				SDL_EndGPUCopyPass(mcp);
				ghv[n] = 1; gmw[n] = pend_rw; gmh[n] = pend_rh;
			}
		}
		pend_mv = 0;
		if (cmd) {
			if (gtl[n] > 1) SDL_GenerateMipmapsForGPUTexture(cmd, gtex[n]);
			if (SDL_SubmitGPUCommandBuffer(cmd)) {
				gidx = n; gnew = 1; new_frame = 0; gready_us[n] = now_us();
				published = 1;
			} else SDL_LogWarn(SDL_LOG_CATEGORY_RENDER, "Game frame submission failed: %s", SDL_GetError());
		}
	}
	/* A failed submission leaves a visible frame from an earlier interval. */
	wash_history_ready = published;
	if (published) { gqol[n] = gfx_codbod_qol_signals(); gfine_edge_aa[n] = gfx_codbod_fine_edge_aa(); gairbase_weight[n] = gfx_codbod_airbase_weight(); }
	wash_history_annotated = published && annotated;
	pthread_mutex_unlock(&lock);
	if (published) wake_present_loop();
}
/* RECOMP_OVERLAY_DUMP=path.ppm (a verification aid, no window needed): the first time this frame
 * passes through here, render the in-game menu once, forced open, over a copy of it, and write the
 * result -- then let the run carry on exactly as before. It calls overlay_render_forced, never
 * overlay_open/overlay_is_open, so nothing else that keys off the overlay being open (display.c's
 * pause gate, this file's own input routing and audio mute above) is ever affected by it; a run with
 * this unset pays one cached getenv and a branch, same as metrics.c's RECOMP_OSD_DUMP. Works with
 * either graphics backend: by the time window_present is called, RECOMP_GFX=gpu has already synced
 * its rendered frame into this same guest memory (gfx_gpu.c's present, for exactly this reason). */
static void overlay_dump_maybe(uint32_t base, uint32_t w, uint32_t h, uint32_t pitch) {
	static int done = -1;
	if (done < 0) { const char *e = getenv("RECOMP_OVERLAY_DUMP"); done = e ? 0 : 1; }
	if (done) return;
	/* vitarecomp test sets RECOMP_SHOT_LAST to the frame it's capturing (TEST_FRAMES) and exits the
	 * process right after writing that shot -- one window_present call later than this one, which as
	 * a result never happens (gfx_soft.c's gfx_soft_present calls shot() then checks that exit
	 * before it ever reaches window_present). Wait for the LAST window_present call the run will
	 * ever make instead: display_frames() reaches RECOMP_SHOT_LAST exactly once, on the call right
	 * before that exit -- as close to the shot frame as this hook can structurally get, and the same
	 * scene. Standalone (no RECOMP_SHOT_LAST), fire on the first frame there is. */
	extern uint64_t display_frames(void);
	static long target = -2; if (target == -2) { const char *e = getenv("RECOMP_SHOT_LAST"); target = e ? atol(e) : -1; }
	if (target >= 0 && (long)display_frames() != target) return;
	done = 1;
	const char *path = getenv("RECOMP_OVERLAY_DUMP");
	if (!gpu) { fprintf(stderr, "RECOMP_OVERLAY_DUMP: no GPU device, skipping\n"); return; }
	if (!overlay_init(gpu, 0, SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM)) { fprintf(stderr, "RECOMP_OVERLAY_DUMP: overlay_init failed\n"); return; }
	uint8_t *tmp = malloc(4u * w * h);
	if (!tmp) return;
	for (uint32_t y = 0; y < h; y++) memcpy(tmp + 4u * w * y, G(base + 4 * pitch * y), 4u * w);
	SDL_GPUTextureCreateInfo ci = { .type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
		.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER | SDL_GPU_TEXTUREUSAGE_COLOR_TARGET,
		.width = w, .height = h, .layer_count_or_depth = 1, .num_levels = 1, .sample_count = SDL_GPU_SAMPLECOUNT_1 };
	SDL_GPUTexture *tex = SDL_CreateGPUTexture(gpu, &ci);
	SDL_GPUTransferBufferCreateInfo uci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = 4u * w * h };
	SDL_GPUTransferBuffer *up = SDL_CreateGPUTransferBuffer(gpu, &uci);
	SDL_GPUTransferBufferCreateInfo dci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = 4u * w * h };
	SDL_GPUTransferBuffer *down = SDL_CreateGPUTransferBuffer(gpu, &dci);
	if (!tex || !up || !down) {
		fprintf(stderr, "RECOMP_OVERLAY_DUMP: out of GPU memory\n"); free(tmp);
		if (tex) SDL_ReleaseGPUTexture(gpu, tex);
		if (up) SDL_ReleaseGPUTransferBuffer(gpu, up);
		if (down) SDL_ReleaseGPUTransferBuffer(gpu, down);
		return;
	}
	/* RECOMP_OVERLAY_DUMP_UI: what to show (overlay.h's overlay_render_forced; default the full menu), one
	 * dump per comma-separated entry, each over a fresh copy of the same frame, named f_<entry>.ppm when
	 * there are several */
	char uis[256]; snprintf(uis, sizeof uis, "%s", getenv("RECOMP_OVERLAY_DUMP_UI") ? getenv("RECOMP_OVERLAY_DUMP_UI") : "menu");
	int several = strchr(uis, ',') != 0;
	for (char *ui = strtok(uis, ","); ui; ui = strtok(0, ",")) {
		if (!active && (!strcmp(ui, "qol") || !strcmp(ui, "controls-bindings"))) {
			char mode[16];
			kb_reload();
			__atomic_store_n(&kbm_on, strcmp(settings_str("input_mode", "kbm", mode, sizeof mode), "pad") != 0, __ATOMIC_RELEASE);
		}
		void *dst = SDL_MapGPUTransferBuffer(gpu, up, true);
		if (dst) { memcpy(dst, tmp, 4u * w * h); SDL_UnmapGPUTransferBuffer(gpu, up); }
		/* three command buffers in order: the frame's upload; the overlay's own (overlay_render_forced
		 * submits one per frame it draws -- the ImGui backend's buffers are per frame; the closed-state
		 * modes draw the HUD, RECOMP_OSD's lines, under the bar in that same frame, as the live path does);
		 * the download. The device runs them in submission order. */
		SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu);
		SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
		SDL_GPUTextureTransferInfo si = { .transfer_buffer = up, .pixels_per_row = w, .rows_per_layer = h };
		SDL_GPUTextureRegion dr = { .texture = tex, .w = w, .h = h, .d = 1 };
		SDL_UploadToGPUTexture(cp, &si, &dr, true);
		SDL_EndGPUCopyPass(cp);
		SDL_SubmitGPUCommandBuffer(cmd);
		overlay_render_forced(gpu, tex, w, h, ui);   /* draws over the uploaded frame: LOAD, not CLEAR */
		cmd = SDL_AcquireGPUCommandBuffer(gpu);
		SDL_GPUCopyPass *cp2 = SDL_BeginGPUCopyPass(cmd);
		SDL_GPUTextureRegion sr = { .texture = tex, .w = w, .h = h, .d = 1 };
		SDL_GPUTextureTransferInfo dt = { .transfer_buffer = down, .pixels_per_row = w, .rows_per_layer = h };
		SDL_DownloadFromGPUTexture(cp2, &sr, &dt);
		SDL_EndGPUCopyPass(cp2);
		SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
		if (fence) { SDL_WaitForGPUFences(gpu, true, &fence, 1); SDL_ReleaseGPUFence(gpu, fence); }
		char out[600]; const char *dot = strrchr(path, '.');
		if (several) snprintf(out, sizeof out, "%.*s_%s%s", (int)(dot ? dot - path : (long)strlen(path)), path, ui, dot ? dot : "");
		else snprintf(out, sizeof out, "%s", path);
		const uint8_t *px = SDL_MapGPUTransferBuffer(gpu, down, false);
		FILE *f = px ? fopen(out, "wb") : 0;
		if (f) {
			fprintf(f, "P6\n%u %u\n255\n", w, h);
			for (uint32_t i = 0; i < w * h; i++) fwrite(px + 4 * i, 1, 3, f);
			fclose(f);
			fprintf(stderr, "    overlay: wrote the %ux%u dump (%s) to %s\n", w, h, ui, out);
		} else fprintf(stderr, "RECOMP_OVERLAY_DUMP: cannot write %s (%s)\n", out, SDL_GetError());
		if (px) SDL_UnmapGPUTransferBuffer(gpu, down);
	}
	free(tmp);
	SDL_ReleaseGPUTransferBuffer(gpu, down); SDL_ReleaseGPUTransferBuffer(gpu, up); SDL_ReleaseGPUTexture(gpu, tex);
}
void window_present(uint32_t base, uint32_t w, uint32_t h, uint32_t pitch) {
	if (!w || !h || w > 4096 || h > 4096) return;
	overlay_dump_maybe(base, w, h, pitch);
	if (!active) return;
	pthread_mutex_lock(&lock);
	const int wake = !gnew && !new_frame;
	gnew = 0; gshow = -1;   /* a software frame supersedes any GPU one */
	wash_history_ready = 0;
	wash_history_annotated = 0;
	if (!frame || fw != w || fh != h) { free(frame); frame = malloc(4 * w * h); fw = w; fh = h; }
	for (uint32_t y = 0; y < h; y++) memcpy(frame + 4 * w * y, G(base + 4 * pitch * y), 4 * w);
	new_frame = 1;
	pthread_mutex_unlock(&lock);
	if (wake) wake_present_loop();
}

static void pad_script_tick(void);   /* RECOMP_PAD_SCRIPT: the scripted controller (defined after pad_input) */
static float codbod_pad_look_gain(const char *key) {
	const double gain = settings_float(key, 1.0);
	return gain >= 0.25 && gain <= 3.0 ? (float)gain : 1.0f;
}

static void codbod_reload_pad_look(void) {
    float x = codbod_pad_look_gain("codbod_gamepad_look_x");
    float y = codbod_pad_look_gain("codbod_gamepad_look_y");
    __atomic_store(&codbod_pad_look_scale[0], &x, __ATOMIC_RELAXED);
    __atomic_store(&codbod_pad_look_scale[1], &y, __ATOMIC_RELAXED);
}
void window_codbod_pad_look_gains(float *x, float *y) {
	const int pad_camera = __atomic_load_n(&codbod_pad_camera_active, __ATOMIC_ACQUIRE) && !window_kbm_active();
    if (!pad_camera) { *x = *y = 1.0f; return; }
    __atomic_load(&codbod_pad_look_scale[0], x, __ATOMIC_RELAXED);
    __atomic_load(&codbod_pad_look_scale[1], y, __ATOMIC_RELAXED);
}

void window_input(uint32_t *b, uint8_t s[4]) {
	pad_script_tick();
	const uint32_t menu_keys = __atomic_load_n(&codbod_menu_direction_buttons, __ATOMIC_RELAXED);
	*b = (buttons & ~(L3 | R3 | PAD_L2 | PAD_R2)) | codbod_menu_buttons() |
	     menu_keys |
	     __atomic_load_n(&cascade_prone_button, __ATOMIC_RELAXED) |
	     __atomic_load_n(&cascade_square, __ATOMIC_RELAXED) |
	     __atomic_load_n(&codbod_wheel_button, __ATOMIC_RELAXED);
	if (menu_keys & TRIANGLE) *b &= ~SELECT;
	const uint64_t movie = codbod_movie_owner();
	if (__atomic_load_n(&codbod_cutscene_cross, __ATOMIC_ACQUIRE)) *b &= ~CROSS;
	if (movie) {
		*b &= ~(CROSS | CIRCLE);
		/* The guest campaign player binds its stop command to Cancel. */
		if (movie == __atomic_load_n(&codbod_movie_skip_owner, __ATOMIC_ACQUIRE)) *b |= CIRCLE;
	}
	for (int i = 0; i < 4; i++) s[i] = sticks[i];
	if (frame_mouse_mode) frame_mouse_sample(s + 2);
	/* the sticks are the touch cursor while a bumper is held -- unless the touchpad is doing the touching
	 * (RB held only to put its fingers on the rear panel: the sticks stay the game's) */
	if (cur_mode && !touchpad_active()) s[0] = s[1] = s[2] = s[3] = 128;
	if (gesture_wanted()) s[2] = s[3] = 128;   /* a gesture window: the right stick flicks a swipe (window_touch_gesture_hint) */
	if (twist_wanted() && !window_kbm_active()) s[0] = s[1] = s[2] = s[3] = 128;   /* a twist: the sticks are its fingers (window_touch_twist_hint) */
	if (tilt_section && (window_kbm_active() || !pad_gyro)) s[0] = 128;   /* a tilt section: left/right is the tilt (A / D, a gyro-less pad's stick), not a step or a steer */
}
/* a PS TV's pad (display.c: the "2" reads of port 1): the handheld's L and R are its L1 and R1, as a PS TV gives them to a
 * game that never asks; the other shoulder pair is its L2 and R2, and the stick clicks are there */
void window_input_pad2(uint32_t *b, uint8_t s[4]) {
	const uint32_t v = buttons;
	window_input(b, s);
	*b = (*b & ~(LTRIG | RTRIG)) | (v & LTRIG ? L1 : 0) | (v & RTRIG ? R1 : 0) | (v & PAD_L2 ? LTRIG : 0) | (v & PAD_R2 ? RTRIG : 0) | (v & (L3 | R3));
}

/* the Vita input an action presses (L and R, and L2 and R2, are the shoulder code's below) */
static uint32_t pad_action_bit(int a) {
	switch (a) {
	case PBA_CROSS: return CROSS; case PBA_CIRCLE: return CIRCLE; case PBA_SQUARE: return SQUARE; case PBA_TRIANGLE: return TRIANGLE;
	case PBA_START: return START; case PBA_SELECT: return SELECT;
	case PBA_UP: return UP; case PBA_DOWN: return DOWN; case PBA_LEFT: return LEFT; case PBA_RIGHT: return RIGHT;
	case PBA_L3: return L3; case PBA_R3: return R3;
	default: return 0;
	}
}
_Static_assert(SDL_GAMEPAD_BUTTON_SOUTH == 0 && SDL_GAMEPAD_BUTTON_BACK == 4 && SDL_GAMEPAD_BUTTON_START == 6 && SDL_GAMEPAD_BUTTON_RIGHT_STICK == 8 &&
               SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER == 10 && SDL_GAMEPAD_BUTTON_DPAD_RIGHT == 14 && SDL_GAMEPAD_BUTTON_MISC1 == 15 && SDL_GAMEPAD_BUTTON_TOUCHPAD == 20,
               "padbind.h numbers the buttons as SDL does");
static int pad_input_down(SDL_Gamepad *pad, int in) {   /* an input as held now (a trigger: past its press point) */
	if (in == PBI_LTRIG || in == PBI_RTRIG) return ptrig[in - PBI_LTRIG];
	return pad && in >= 0 && SDL_GetGamepadButton(pad, (SDL_GamepadButton)in);
}
/* The two shoulder pairs, whichever physical pair each is ("shoulder_buttons": the triggers by default are pad_main).
 * pad_main: the game's L and R; with the touch cursor up (the other pair held) a press is the cursor's touch, like
 * Cross (two cursors: both go down), and a press that touched sends no L/R until it is let go, whatever the other pair
 * does meanwhile. pad_second: held, the touch cursor (left: the front panel, right: the rear; right wins when both are
 * held); a game playing a PS TV has no touch, and there it is the pad's L2 and R2. k: 0 left, 1 right. */
static void pad_main(SDL_Gamepad *pad, int k, int dn) {
	(void)pad;
	int *on = k ? &rtrig_on : &ltrig_on; const uint32_t bit = k ? RTRIG : LTRIG;
	if (dn && !*on) { *on = 1; if (cur_mode) { cur_trig[k] = trig_touch[k] = 1; } else buttons |= bit; }
	else if (!dn && *on) { *on = 0; buttons &= ~bit; cur_trig[k] = trig_touch[k] = 0; }
	cur_down = cur_mode && (cur_cross || cur_trig[0] || cur_trig[1]);
}
static void pad_second(SDL_Gamepad *pad, int k, int dn) {
	if (display_pstv_active()) { const uint32_t bit = k ? PAD_R2 : PAD_L2; if (dn) buttons |= bit; else buttons &= ~bit; return; }
	if (k) rb_held = dn; else lb_held = dn;
	int m = rb_held ? 2 : lb_held ? 1 : 0;
	if (m != cur_mode) { cur_cross = cur_trig[0] = cur_trig[1] = 0; cur2_on = 0; cur_used_l = cur_used_r = 0; }   /* a cursor touch (and the split) ends with its mode */
	if (m && !cur_mode && pad && pad_input_down(pad, pbind.in[PBA_CROSS])) { cur_cross = 1; buttons &= ~CROSS; }   /* Cross already held: it's the touch now, not Cross */
	if (m && !cur_mode) for (int j = 0; j < 2; j++) if (j ? rtrig_on : ltrig_on) { cur_trig[j] = trig_touch[j] = 1; buttons &= ~(j ? RTRIG : LTRIG); }   /* L or R already held: the touch too */
	cur_mode = m;
	cur_down = m && (cur_cross || cur_trig[0] || cur_trig[1]);
}
/* display.c's layout card is offered only with a controller there: SDL's own list too, before the loop has seen its event */
static int pad_connected;   /* (the window loop's gamepad, for other threads) */
int window_gamepad_connected(void) { return __atomic_load_n(&pad_connected, __ATOMIC_RELAXED) || (active && SDL_HasGamepad()); }
static SDL_Gamepad *open_gamepad(const char *preferred, SDL_JoystickID removed) {
    int count = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&count);
    SDL_Gamepad *pad = NULL;
    if (preferred && *preferred) {
        for (int i = 0; i < count && !pad; ++i) {
            if (ids[i] == removed) continue;
            char guid[33];
            SDL_GUIDToString(SDL_GetGamepadGUIDForID(ids[i]), guid, sizeof guid);
            if (!strcmp(guid, preferred)) pad = SDL_OpenGamepad(ids[i]);
        }
    }
    for (int i = 0; i < count && !pad; ++i)
        if (ids[i] != removed) pad = SDL_OpenGamepad(ids[i]);
    SDL_free(ids);
    return pad;
}

static void codbod_gamepad_light(SDL_Gamepad *pad, int playing) {
    if (!pad) return;
    const SDL_GamepadType type = SDL_GetRealGamepadType(pad);
    if ((type != SDL_GAMEPAD_TYPE_PS4 && type != SDL_GAMEPAD_TYPE_PS5) ||
        !SDL_GetBooleanProperty(SDL_GetGamepadProperties(pad), SDL_PROP_GAMEPAD_CAP_RGB_LED_BOOLEAN, false)) return;
    if (playing) {
        if (SDL_SetGamepadLED(pad, 255, 123, 33)) fprintf(stderr, "gamepad: Reclassified lightbar applied\n");
    }
    else SDL_SetGamepadLED(pad, 0, 0, 0);
}

static void attach_gamepad(SDL_Gamepad *pad, int codbod, int keyboard_only) {
    // Seed haptics from the initial device too. An incidental mouse move
    // before the first pad event must not silence an already active pad.
    if (codbod) codbod_pad_haptics = pad && !keyboard_only && !kbm_auto;
    publish_prompt_pad(pad);
    overlay_set_gamepad(keyboard_only ? NULL : pad);
    __atomic_store_n(&pad_connected, pad != NULL, __ATOMIC_RELAXED);
    pad_gyro = 0;
    pad_aim_sensor = 0;
    codbod_gyro_gate(0);
    if (!pad) return;
    const bool gyro = SDL_GamepadHasSensor(pad, SDL_SENSOR_GYRO) &&
        SDL_SetGamepadSensorEnabled(pad, SDL_SENSOR_GYRO, true);
    const bool accel = SDL_GamepadHasSensor(pad, SDL_SENSOR_ACCEL) &&
        SDL_SetGamepadSensorEnabled(pad, SDL_SENSOR_ACCEL, true);
    pad_gyro = gyro && accel;
    pad_aim_sensor = gyro;
    if (codbod && !keyboard_only) codbod_gamepad_light(pad, 1);
    const char *name = SDL_GetGamepadName(pad);
    fprintf(stderr, "gamepad: %s%s%s%s\n", name ? name : "?",
        SDL_GetNumGamepadTouchpads(pad) > 0 ? ", touchpad" : "", gyro ? ", gyro" : "",
        SDL_GetBooleanProperty(SDL_GetGamepadProperties(pad), SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN, false) ? ", rumble" : "");
}

/* keyboard or mouse tried to play the game in the PS TV layout, a controller's only: the notice why, once a run */
static int kbm_pstv_said;
/* A wheel burst keeps the HUD visible even between accepted switch presses. */
static void codbod_wheel_tick(int enabled, int request) {
	static uint64_t until, ready;
	const uint64_t now = SDL_GetTicks();
	if (!enabled || (buttons & TRIANGLE)) {
		until = 0;
	} else if (request) {
		gfx_codbod_refresh_weapon_feedback();
		if (now >= ready) {
			until = now + 60;
			ready = now + 125;
		}
	}
	__atomic_store_n(&codbod_wheel_button, now < until ? TRIANGLE : 0, __ATOMIC_RELAXED);
}

static void kbm_used(void) {
	if (kbm_pstv_said || !display_pstv_active()) return;
	kbm_pstv_said = 1;
	overlay_toast_titled("Controller layout", "The PS TV layout is for a controller: keyboard and mouse don't play the game in it. For them, choose touch controls when the game starts (or [F10] > Game > Controller layout).", 10.0);
}
static void publish_input_mode(int keyboard_mouse, const char *mode) {
    if (keyboard_mouse == window_kbm_active()) return;
    if (!keyboard_mouse && frame_mouse_mode) {
        frame_mouse_capture(0);
        __atomic_store_n(&mouse_look_active, 0, __ATOMIC_RELAXED);
        if (kbm_lmb) buttons &= ~RTRIG;
        if (kbm_rmb) buttons &= ~LTRIG;
        kbm_lmb = kbm_rmb = 0;
    }
    __atomic_store_n(&kbm_on, keyboard_mouse, __ATOMIC_RELEASE);
    const int automatic = !strcmp(mode, "auto");
    fprintf(stderr, "    input: %s (%s%s, frame %llu)\n",
            keyboard_mouse ? "keyboard and mouse" : "the controller",
            automatic ? "" : "Play with: ",
            automatic ? (kbm_why[0] ? kbm_why : "start") : mode,
            (unsigned long long)display_frames());
    static int said;
    if (keyboard_mouse && !said && !frame_mouse_mode) {
        said = 1;
        overlay_toast_titled("Keyboard & mouse", "The mouse looks and aims -- hold [Alt] for the cursor\nControls: [F10]", 6.0);
    }
}

static void pad_took_input(const char *event, int control) {
    codbod_pad_haptics = 1;
    kbm_auto = 0;
    snprintf(kbm_why, sizeof kbm_why, "pad %s %d", event, control);
    if (!frame_mouse_mode || !window_kbm_active()) return;

    char mode[8];
    if (!strcmp(settings_str("input_mode", "auto", mode, sizeof mode), "auto")) {
        publish_input_mode(0, "auto");
        pad_sticks(-1);
    }
}

static int pad_stick_active(int axis, int value) {
    const float x = value / 32768.0f;
    const float y = pad_raw[axis ^ 1] / 32768.0f;
    const float dz = (float)settings_float("stick_deadzone", 0.0);
    const float threshold = fminf(0.5f, fmaxf(0.18f, dz));
    return x*x + y*y > threshold*threshold;
}

/* a controller input pressed or let go (a button's id, or a trigger past its press point): whatever it is bound to */
static void cascade_dispatch_button(SDL_Gamepad *pad, int a, int dn) {
	if (a < 0) return;
	if (a == PBA_L || a == PBA_R) pad_main(pad, a == PBA_R, dn);
	else if (a == PBA_L2 || a == PBA_R2) pad_second(pad, a == PBA_R2, dn);
	else if (a == PBA_CROSS && (cur_mode || cur_down || cur_cross)) {
		cur_cross = dn && cur_mode;            /* Cross is the touch while the cursor's pair is held */
		cur_down = cur_mode && (cur_cross || cur_trig[0] || cur_trig[1]);
		if (!dn) buttons &= ~CROSS;            /* (a Cross pressed before the pair, let go after) */
	} else {
		if (a == PBA_R3 && dn) motion_recenter();   /* R3 (the Vita has no stick clicks): the gyro's heading becomes straight ahead */
		if (dn) buttons |= pad_action_bit(a); else buttons &= ~pad_action_bit(a);
	}
}
/* Capture and prompt publication share the parsed Cascade bindings. */
#include "cascade_input.h"
const char *window_custom_device(void) {
    return cascade_raw && SDL_JoystickConnected(cascade_raw) ? SDL_GetJoystickName(cascade_raw) : NULL;
}

static int codbod_cutscene_cross_pressed(SDL_Gamepad *pad, int source) {
	int count = 0;
	const bool *keys = SDL_GetKeyboardState(&count);
	CascadeInput input = cascade_inputs[source][PBA_CROSS];
	if (input.kind == CAS_NONE && source == 0) {
		const SDL_Keycode key = kb_binds[KB_CROSS].kc;
		if (key != SDLK_UNKNOWN) input = (CascadeInput){CAS_KEY, SDL_GetScancodeFromKey(key, NULL), 1};
	} else if (input.kind == CAS_NONE && source == 1 && pbind.in[PBA_CROSS] >= 0) {
		input = (CascadeInput){CAS_PAD, pbind.in[PBA_CROSS], 1};
	}
	return cascade_sample(input, pad, keys, count, SDL_GetMouseState(NULL, NULL)) > .55f;
}

static int codbod_menu_tab_shortcut(void) {
	if (!window_kbm_active()) return 0;
	const PromptIcon icon = window_codbod_bound_icon(PBA_TRIANGLE);
	return icon.style == PROMPT_MOUSE_WHEEL_BOTH || !icon.style;
}

PromptIcon window_codbod_target_trigger(void) {
    return prompt_pad_icon(PBI_RTRIG,-1,1);
}

PromptIcon window_codbod_movement_icon(int direction) {
    if ((unsigned)direction>=4) return (PromptIcon){0};
    PromptIcon icon=window_codbod_bound_icon(CAS_DIR+direction);
    if (!icon.style && window_kbm_active())
        icon=prompt_icon_from_cap(__atomic_load_n(&prompt_movement[direction],__ATOMIC_ACQUIRE));
    return icon;
}

PromptIcon window_codbod_menu_icon(int action) {
	PromptIcon icon = window_codbod_bound_icon(action);
	if (!window_kbm_active()) return icon;
	if (action == PBA_TRIANGLE && codbod_menu_tab_shortcut())
		return (PromptIcon){.style = PROMPT_KEY, .label = "TAB"};
	if (!icon.style || icon.style == PROMPT_MOUSE_LEFT || icon.style == PROMPT_MOUSE_RIGHT)
		return (PromptIcon){.style = action == PBA_CIRCLE ? PROMPT_MOUSE_RIGHT : PROMPT_MOUSE_LEFT};
	return icon;
}
static void pad_input(SDL_Gamepad *pad, int in, int dn) {
    if (!pb_loaded) kb_reload();
    if (!cascade_custom) {
        const int action=pb_find(&pbind,in);
        if (action!=PBA_SQUARE || !pad || !cascade_manages_square(1))
            cascade_dispatch_button(pad,action,dn);
    }
}
static void pad_resync(SDL_Gamepad *pad) {
    if (cascade_custom) return;   /* L and R as held now (the menu closing): no event says so */
	for (int k = 0; k < 2; k++) {
		ptrig[k] = pad && SDL_GetGamepadAxis(pad, k ? SDL_GAMEPAD_AXIS_RIGHT_TRIGGER : SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > 12000;
		if (pad) pad_main(pad, k, pad_input_down(pad, pbind.in[k ? PBA_R : PBA_L]));
	}
}
/* RECOMP_PAD_SCRIPT: a scripted controller for probes (INSTR-16 D4), no hardware needed. Comma-separated
 * state events "frame:input=value", where input is a padbind.h input name (south, west, dpup, start, ...,
 * lefttrigger/righttrigger) or an axis name (leftx/lefty/rightx/righty/lefttrigger/righttrigger); each
 * event holds from its frame on until the next event for that input. Buttons go through the same
 * pad_input() path a real pad's events take, so the persisted padbind_* settings apply; axes go through
 * pad_sticks(), so the persisted stick_deadzone applies. The read counter is one window_input() call
 * (a game frame in the normal loop). */
typedef struct { uint64_t frame; int in, axis; int32_t val; } PadScriptEvent;
static PadScriptEvent pscript[64]; static int n_pscript, pscript_idx, pscript_loaded;
static int16_t pscript_btn[64];   /* last value per scripted input id (button state) */
static void pad_script_apply(PadScriptEvent *e) {
	if (e->axis >= 0) {
		pad_raw[e->axis] = (int16_t)e->val; pad_sticks(e->axis / 2);
		if (e->axis == 4) { ptrig[0] = e->val > 12000; pad_input(0, PBI_LTRIG, ptrig[0]); }
		if (e->axis == 5) { ptrig[1] = e->val > 12000; pad_input(0, PBI_RTRIG, ptrig[1]); }
		return;
	}
	const int want = e->val != 0;
	if (e->in >= 0 && e->in < 64 && pscript_btn[e->in] != want) { pscript_btn[e->in] = (int16_t)want; pad_input(0, e->in, want); }
}
static void pad_script_tick(void) {
	if (!pscript_loaded) {
		pscript_loaded = 1;
		for (int i = 0; i < 64; i++) pscript_btn[i] = -1;
		const char *s = getenv("RECOMP_PAD_SCRIPT");
		if (s && *s) {
			for (const char *p = s; *p && n_pscript < 64; ) {
				char name[32]; unsigned long long fr = strtoull(p, (char **)&p, 10);
				if (*p != ':') break; p++;
				int n = 0; while (*p && *p != '=' && *p != ',' && n < (int)sizeof name - 1) name[n++] = *p++;
				name[n] = 0;
				if (*p != '=') break; p++;
				long val = strtol(p, (char **)&p, 10);
				PadScriptEvent ev = { fr, -1, -1, (int32_t)val };
				if (!strcmp(name, "leftx") || !strcmp(name, "lx")) ev.axis = 0;
				else if (!strcmp(name, "lefty") || !strcmp(name, "ly")) ev.axis = 1;
				else if (!strcmp(name, "rightx") || !strcmp(name, "rx")) ev.axis = 2;
				else if (!strcmp(name, "righty") || !strcmp(name, "ry")) ev.axis = 3;
				else if (!strcmp(name, "lefttrigger") || !strcmp(name, "l2")) ev.axis = 4;
				else if (!strcmp(name, "righttrigger") || !strcmp(name, "r2")) ev.axis = 5;
				else { int in = pb_input_parse(name); if (in >= 0) ev.in = in; }
				if (ev.axis >= 0 || ev.in >= 0) pscript[n_pscript++] = ev;
				if (*p == ',') p++;
			}
			fprintf(stderr, "    scripted pad: %d events from RECOMP_PAD_SCRIPT\n", n_pscript);
		}
	}
	static uint64_t read_frame;
	read_frame++;
	while (pscript_idx < n_pscript && pscript[pscript_idx].frame <= read_frame) pad_script_apply(&pscript[pscript_idx++]);
}

typedef struct { void *(*fn)(void *); void *arg; } Game;
static void *game_main(void *p) { Game *g = p; g->fn(g->arg); return 0; }

/* (re)create the GPU-side texture + transfer buffer that the CPU frame is uploaded into, when its
 * size changes; returns 0 if the GPU texture isn't ready (e.g. device/window not yet claimed) */
static SDL_GPUTexture *src_tex;
static SDL_GPUTransferBuffer *xfer;
static uint32_t stw, sth;
static int ensure_src_texture(uint32_t w, uint32_t h) {
	if (src_tex && stw == w && sth == h) return 1;
	if (src_tex) SDL_ReleaseGPUTexture(gpu, src_tex);
	if (xfer) SDL_ReleaseGPUTransferBuffer(gpu, xfer);
	SDL_GPUTextureCreateInfo tci = {
		.type = SDL_GPU_TEXTURETYPE_2D, .format = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM,
		.usage = SDL_GPU_TEXTUREUSAGE_SAMPLER, .width = w, .height = h, .layer_count_or_depth = 1, .num_levels = 1,
		.sample_count = SDL_GPU_SAMPLECOUNT_1,
	};
	src_tex = SDL_CreateGPUTexture(gpu, &tci);
	SDL_GPUTransferBufferCreateInfo xci = { .usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD, .size = 4 * w * h };
	xfer = src_tex ? SDL_CreateGPUTransferBuffer(gpu, &xci) : 0;
	stw = w; sth = h;
	return src_tex && xfer;
}

static const char *window_title_base(void) {
#ifdef RECLASSIFIED_VERSION
	return "Reclassified   Version " RECLASSIFIED_VERSION;
#else
	const char *name = getenv("RECOMP_GAME_NAME");
	return name && *name ? name : "Project Nativ";
#endif
}

static int shader_prepare_progress(const char *stage, int done, int total) {
	SDL_Event e;
	while (SDL_PollEvent(&e)) {
		if (e.type == SDL_EVENT_QUIT || e.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) return 0;
	}
#ifndef RECLASSIFIED_VERSION
	if (win) {
		static Uint64 next;
		const Uint64 now = SDL_GetTicks();
		if (now >= next) {
			char title[256];
			if (total) snprintf(title, sizeof title, "%s - %s (%d / %d)", window_title_base(), stage, done, total);
			else snprintf(title, sizeof title, "%s - %s", window_title_base(), stage);
			SDL_SetWindowTitle(win, title);
			next = now + 120;
		}
	}
#endif
	return 1;
}

static void shader_prepare_before_guest(void) {
	const char *mode = getenv("RECOMP_SHADER_PREPARE"), *title = getenv("RECOMP_TITLE");
	if (!mode || !title || strcmp(title, "PCSB00232") || (strcmp(mode, "1") && strcmp(mode, "confirm"))) return;
	/* "1" is the launch-path mode: nobody is watching dialogs there, so a FAILED prepare degrades
	 * to the ordinary first-use builds (playable, the known entry-time stalls) instead of killing
	 * the launch; the user-initiated cancels and the "confirm" mode keep the fail-fast exits. */
	const int silent = !strcmp(mode, "1");
	const char *const nonfatal = silent ? "; non-fatal (RECOMP_SHADER_PREPARE=1), continuing with first-use builds\n" : "\n";
	extern int gfx_gpu_prepare_shaders(int (*progress)(const char *, int, int), int *partial);
	extern void display_set_paused(int on);
	display_set_paused(1);
	int partial;
	int accepted = 1;
	const int ready = gfx_gpu_prepare_shaders(shader_prepare_progress, &partial);
	if (ready < 0) { fprintf(stderr, "    gpu: preflight cancelled before guest startup\n"); exit(0); }
	if (!ready) {
		fprintf(stderr, "    gpu: preflight failed before guest startup (GPU, index or recipes unavailable)%s", nonfatal);
		if (silent) { accepted = 0; goto finish; }
		if (win) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Shader preparation failed",
		                                  "No usable shader set could be prepared. See the launcher session log.", win);
		exit(2);
	}
	if (win) {
		extern int post_prepare(SDL_GPUDevice *, SDL_GPUTextureFormat);
		if (!post_prepare(gpu, SDL_GetGPUSwapchainTextureFormat(gpu, win))) partial = 1;
	}
	if (!shader_prepare_progress("Shader preparation complete", 0, 0)) {
		fprintf(stderr, "    gpu: preflight cancelled before guest startup\n");
		exit(0);
	}
	if (win && !strcmp(mode, "confirm")) {
		const SDL_MessageBoxButtonData buttons[] = {
			{ SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 0, "Close" },
			{ SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, "Play" },
		};
		const SDL_MessageBoxData dialog = {
			.flags = SDL_MESSAGEBOX_INFORMATION,
			.window = win,
			.title = "Shader preparation complete",
			.message = partial ? "The available recorded shaders are ready. Some variants could not be prepared."
			                   : "Recorded shaders and graphics pipelines are ready in this session.",
			.numbuttons = 2,
			.buttons = buttons,
		};
		int selected = 0;
		if (!SDL_ShowMessageBox(&dialog, &selected) || selected != 1) {
			fprintf(stderr, "    gpu: preflight closed before guest startup\n");
			exit(0);
		}
	}
finish:
	if (win) SDL_SetWindowTitle(win, window_title_base());
	display_set_paused(0);
	if (accepted) fprintf(stderr, "    gpu: preflight accepted, starting guest\n");
}

/* run fn(arg) as the game; with a window, on its own thread while this one shows frames */
void window_run(void *(*fn)(void *), void *arg) {
	extern void codbod_prompt_textures_init(void);
	codbod_prompt_textures_init();
	const char *hl = getenv("RECOMP_HEADLESS");
	const char *rumble_trace = getenv("RECOMP_CODBOD_RUMBLE_TRACE");
	codbod_rumble_trace = rumble_trace && !strcmp(rumble_trace, "1");
	SDL_SetHint(SDL_HINT_JOYSTICK_ENHANCED_REPORTS, "auto");
	if ((hl && *hl && *hl != '0') || !SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
		if (!(hl && *hl && *hl != '0')) fprintf(stderr, "no window (%s): running headless\n", SDL_GetError());
		/* RECOMP_GFX=gpu needs an SDL_GPUDevice even here: gfx_gpu.c never presents to a window
		 * swapchain (window.c's own present loop below does that, for the software backend's
		 * frame, and isn't reached in headless mode) -- it only renders into its own offscreen
		 * colour/depth textures and reads them back for RECOMP_SHOT/window_present, neither of
		 * which needs a window. SDL_GPU itself still needs SDL_INIT_VIDEO initialised. */
		extern void *gfx_gpu_create_device(void);
		if (SDL_Init(SDL_INIT_VIDEO)) gpu = gfx_gpu_create_device();
		/* Replays skip the event loop which publishes live bindings. */
		if (window_kb_count()==KB_N) {
			char mode[16];
			kb_reload();
			publish_prompt_pad(NULL);
			__atomic_store_n(&kbm_on,strcmp(settings_str("input_mode","kbm",mode,sizeof mode),"pad")!=0,__ATOMIC_RELEASE);
		}
		if (getenv("RECOMP_OVERLAY_DUMP")) codbod_menu_init();
		shader_prepare_before_guest();
		fn(arg);
		return;
	}
	int scale = getenv("RECOMP_SCALE") ? atoi(getenv("RECOMP_SCALE")) : 1;
	if (scale < 1) scale = 1;
	SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;
#ifdef RECLASSIFIED_CAPTION
	flags |= SDL_WINDOW_HIDDEN;
	/* Start borderless when requested, before Windows can paint a 960x544 caption. */
	if (settings_int("fullscreen", 0)) flags |= SDL_WINDOW_FULLSCREEN;
#endif
	const char *display_point = getenv("RECOMP_DISPLAY_POINT");
	SDL_Point point;
	char trailing;
	SDL_DisplayID by_point = 0;
	if (display_point && sscanf(display_point, "%d,%d%c", &point.x, &point.y, &trailing) == 2)
		by_point = SDL_GetDisplayForPoint(&point);
	const SDL_DisplayID startup_display = mosaic_initial_display(by_point);
	const int centered = SDL_WINDOWPOS_CENTERED_DISPLAY(startup_display);
	/* Establish the monitor before SDL computes the initial fullscreen bounds. */
	SDL_PropertiesID props = SDL_CreateProperties();
	SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, window_title_base());
	SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, 960 * scale);
	SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, 544 * scale);
	SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_FLAGS_NUMBER, flags);
	SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER, centered);
	SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER, centered);
	win = SDL_CreateWindowWithProperties(props);
	SDL_DestroyProperties(props);
	{	/* the app icon (assets/brand): the install's, as vitarecomp run names it (an AppImage's moves on every start), else
		 * the one the build saw */
		const char *ip = getenv("RECOMP_ICON");
#ifdef RECOMP_ICON
		if (!ip) ip = RECOMP_ICON;
#endif
		SDL_Surface *icon = ip ? SDL_LoadPNG(ip) : NULL; if (icon) { SDL_SetWindowIcon(win, icon); SDL_DestroySurface(icon); }
	}
#ifdef RECLASSIFIED_CAPTION
	if (win) {
		extern void reclassified_style_window(void *);
		reclassified_style_window(SDL_GetPointerProperty(SDL_GetWindowProperties(win), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL));
	}
#endif
	{ extern void *gfx_gpu_create_device(void); gpu = gfx_gpu_create_device(); }
	if (gpu) SDL_ClaimWindowForGPUDevice(gpu, win);
	if (gpu) {
		/* the swapchain's present mode. On Vulkan, mailbox where the display has it: with vsync (fifo) this loop's submit
		 * waits for the swapchain image on the GPU's one queue, and every scene the game submits after it waits out the
		 * refresh too. Killzone's CPU reads of its exposure target waited ~6 ms each: 40 fps windowed against 66 headless
		 * (RTX laptop, 2026-10-26), 47 with mailbox. Mailbox doesn't block, so this loop paces itself (self_paced, below).
		 * Metal blocks the CPU in nextDrawable instead, not the queue: vsync there. On Windows,
		 * try immediate when the driver cannot offer mailbox. RECOMP_PRESENT_MODE=fifo|mailbox|immediate */
		const char *pe = getenv("RECOMP_PRESENT_MODE");
		char vsync[8]; settings_str("vsync", "off", vsync, sizeof vsync);   /* (INSTR-16: the overlay's Display page; applies at the next start) */
		if (!pe && !strcmp(vsync, "on")) pe = "fifo";
		/* (with mailbox, Killzone at 3x and 21:9 lost the device in about half its runs: the FRAGCOLOR copy, a blit since,
		 * gfx_gpu.c fetch_blit) */
		SDL_GPUPresentMode pm = pe ? (!strcmp(pe, "immediate") ? SDL_GPU_PRESENTMODE_IMMEDIATE : !strcmp(pe, "mailbox") ? SDL_GPU_PRESENTMODE_MAILBOX : SDL_GPU_PRESENTMODE_VSYNC)
		                           : SDL_GPU_PRESENTMODE_MAILBOX;
#ifdef _WIN32
		if (!pe && !SDL_WindowSupportsGPUPresentMode(gpu, win, pm)) pm = SDL_GPU_PRESENTMODE_IMMEDIATE;
#else
		if (!pe && strcmp(SDL_GetGPUDeviceDriver(gpu), "vulkan")) pm = SDL_GPU_PRESENTMODE_VSYNC;
#endif
		if (pm != SDL_GPU_PRESENTMODE_VSYNC && SDL_WindowSupportsGPUPresentMode(gpu, win, pm) && SDL_SetGPUSwapchainParameters(gpu, win, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, pm)) { self_paced = 1; base_pm = pm; }
		fprintf(stderr, "    window: present mode %s\n", !self_paced ? "vsync" : pm == SDL_GPU_PRESENTMODE_MAILBOX ? "mailbox" : "immediate");
		const SDL_DisplayMode *mode = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(win));
		if (mode && mode->refresh_rate > 0) fprintf(stderr, "    window: display refresh %.2f Hz\n", mode->refresh_rate);
	}
	/* frames the swapchain may have queued for presentation (SDL's default 2): each one is a refresh
	 * between a game's flip and the screen. 1 here -- with the frame picked after the drawable wait
	 * (the present loop) -- is the Vita's single flip; games time their audio against that (Uncharted's
	 * cutscene dialogue ran ~47 ms ahead of the mouths with 2 and the frame picked first, 2026-10-09).
	 * settings "frames_in_flight" 1..3 (RECOMP_FRAMES_IN_FLIGHT wins) */
	if (gpu) {
		frames_in_flight = getenv("RECOMP_FRAMES_IN_FLIGHT") ? atoi(getenv("RECOMP_FRAMES_IN_FLIGHT")) : settings_int("frames_in_flight", 1);
		if (frames_in_flight < 1) frames_in_flight = 1; if (frames_in_flight > 3) frames_in_flight = 3;
		if (!SDL_SetGPUAllowedFramesInFlight(gpu, (Uint32)frames_in_flight)) { fprintf(stderr, "frames in flight %d refused (%s): SDL's 2\n", frames_in_flight, SDL_GetError()); frames_in_flight = 2; }
	}
	if (!gpu) fprintf(stderr, "no GPU device (%s): presenting nothing\n", SDL_GetError());
	/* the overlay's own settings (its Display page), read once here the same way render_scale_init
	 * (gfx_gpu.c) reads "render_scale": the environment doesn't override these two, there being no
	 * scripted test that cares what the window looks like */
	{ char b[16]; settings_str("aspect", "fit", b, sizeof b);
	  aspect_mode = codbod_auto_display() ? ASPECT_FIT : !strcmp(b, "stretch") ? ASPECT_STRETCH : !strcmp(b, "fill") ? ASPECT_FILL : ASPECT_FIT; }   /* window_set_aspect also saves: read it in directly instead, nothing changed yet */
	if (settings_int("fullscreen", 0) && !window_get_fullscreen() && !SDL_SetWindowFullscreen(win, true))
		fprintf(stderr, "    window: fullscreen request failed: %s\n", SDL_GetError());
	if (gpu) overlay_init(gpu, win, SDL_GetGPUSwapchainTextureFormat(gpu, win));
#ifdef RECLASSIFIED_CAPTION
	if (win) SDL_ShowWindow(win);
#endif
	mosaic_apply_display(win, startup_display);
	codbod_menu_init();
	SDL_Cursor *native_cursor = NULL;
	int native_cursor_set = 0;
	const char *title = getenv("RECOMP_TITLE");
	const int codbod_title = title && !strcmp(title, "PCSB00232");
	if (codbod_title) {
		window_reload_shortcut();
		codbod_reload_pad_look();
	}
	char initial_input_mode[8];
	int codbod_fixed_keyboard = codbod_title &&
		!strcmp(settings_str("input_mode", "auto", initial_input_mode, sizeof initial_input_mode), "kbm");
	const char *preferred_pad = getenv("RECOMP_GAMEPAD_GUID");
	SDL_Gamepad *pad = open_gamepad(preferred_pad, 0);
	attach_gamepad(pad, codbod_title, codbod_fixed_keyboard);
	CodBodRumbleState rumble = {0};
	int pad_back = 0, pad_start = 0, pad_combo_latch = 0;
	uint64_t last_overlay_t = 0;
	const char *economy = getenv("RECOMP_CODBOD_PRESENT_ECONOMY");
	/* Only pace duplicate presents. Input and guest frames have priority. */
	uint64_t menu_motion_until = 0;
	int menu_was_open = 0;
	const int fewer_presents = economy && !strcmp(economy, "1");
	if (fewer_presents) frame_ready_event = SDL_RegisterEvents(1);
	const char *mouse_pacing = getenv("RECOMP_CODBOD_MOUSE_PACING");
	frame_mouse_mode = codbod_title && mouse_pacing && !strcmp(mouse_pacing, "8");
	direct_mouse_angles = frame_mouse_mode && getenv("RECOMP_CODBOD_MOUSE_ANGLES") != NULL;
	fixed_mouse_look = direct_mouse_angles && getenv("RECOMP_CODBOD_FIXED_MOUSE_LOOK") != NULL;
	if (frame_mouse_mode) fprintf(stderr, "    CoD: mouse sampled at guest frame boundaries\n");
	if (gpu && codbod_wash_enabled()) {
		extern int post_wash_prepare(SDL_GPUDevice *);
		post_wash_prepare(gpu);
	}
	active = 1;
	shader_prepare_before_guest();
	Game g = {fn, arg};
	pthread_t t;
	pthread_attr_t at; pthread_attr_init(&at);   /* the stack size rides the image-wide --stack reserve; winpthreads would commit this size eagerly */
	pthread_create(&t, &at, game_main, &g);
	for (;;) {
		SDL_Event e;
		int redraw = 0;
		finger_script();
		int wheel_switch = 0;
		mosaic_apply_display(win, 0);
		while (SDL_PollEvent(&e)) {
			if (frame_ready_event && e.type == frame_ready_event) continue;
            if ((e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) ||
                (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.which != SDL_TOUCH_MOUSEID) ||
                (e.type == SDL_EVENT_MOUSE_WHEEL && e.wheel.which != SDL_TOUCH_MOUSEID))
                codbod_pad_haptics = 0;
			if (fewer_presents) {
				if (e.type == SDL_EVENT_WINDOW_EXPOSED || e.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED ||
				    e.type == SDL_EVENT_WINDOW_RESTORED || e.type == SDL_EVENT_KEY_DOWN ||
				    e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP ||
				    e.type == SDL_EVENT_MOUSE_WHEEL || e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN ||
				    e.type == SDL_EVENT_GAMEPAD_BUTTON_UP) redraw = 1;
				if (e.type == SDL_EVENT_MOUSE_MOTION && (overlay_is_open() || !rel_on)) {
					/* Coalesce high-rate pointer motion, never drop the input itself. */
					if (!codbod_title || !overlay_is_open()) redraw = 1;
					else menu_motion_until = now_us() + 450000;
				}
			}
			/* _exit, not SDL_Quit()+exit(): the game thread is still running and may be mid-call
			 * into SDL (audio_output, window_present) or guest code; tearing down SDL subsystems
			 * out from under it raced into a SIGSEGV at a null host function pointer. The OS
			 * reclaims everything on process exit; skip the unsafe graceful-shutdown step. */
			/* (a close request asks first: the quit card, overlay.cpp; a second one while it's up quits) */
			if (e.type == SDL_EVENT_QUIT && !overlay_quit_confirm()) {
				extern void host_summary(const char *why); extern void gfx_gpu_quit(void);
				codbod_rumble_stop(pad, &rumble);
				if (codbod_title) codbod_gamepad_light(pad, 0);
				host_summary("window closed"); gfx_gpu_quit(); _exit(0);
			}
			if (e.type == SDL_EVENT_QUIT) { buttons = 0; touch_down = 0; gamepad_touch_release(); continue; }
			/* fullscreen however it was entered or left -- the window's own button (macOS's green one), the OS's
			 * shortcut, the menu -- is the setting: the next game starts the same way */
			/* Ignore intermediate leave/enter events during a fullscreen monitor move. */
			if ((e.type == SDL_EVENT_WINDOW_ENTER_FULLSCREEN || e.type == SDL_EVENT_WINDOW_LEAVE_FULLSCREEN) &&
			    window_get_fullscreen() == (e.type == SDL_EVENT_WINDOW_ENTER_FULLSCREEN) &&
			    settings_int("fullscreen", 0) != (e.type == SDL_EVENT_WINDOW_ENTER_FULLSCREEN)) {
				save_window_preference("fullscreen", e.type == SDL_EVENT_WINDOW_ENTER_FULLSCREEN);
			}
			/* Handle device lifetime before routing input into a modal or the game. */
			if (e.type == SDL_EVENT_GAMEPAD_ADDED && !pad) {
				pad = open_gamepad(preferred_pad, 0);
				cascade_reload_pending=1;
				attach_gamepad(pad, codbod_title, codbod_fixed_keyboard);
			}
			if (e.type == SDL_EVENT_GAMEPAD_REMAPPED && pad && SDL_GetGamepadID(pad) == e.gdevice.which)
				publish_prompt_pad(pad);
			if (e.type == SDL_EVENT_GAMEPAD_REMOVED && pad && SDL_GetGamepadID(pad) == e.gdevice.which) {
                codbod_pad_haptics = 0;
				codbod_rumble_stop(pad, &rumble);
				overlay_set_gamepad(NULL);
				SDL_CloseGamepad(pad);
				motion_lost();
				gamepad_touch_release();
				buttons = 0;
				pad_back = pad_start = pad_combo_latch = overlay_trigger_down = 0;
				cascade_reload_pending=1;
				for (int i = 0; i < 4; i++) { sticks[i] = 128; pad_raw[i] = 0; }
				pad = open_gamepad(preferred_pad, e.gdevice.which);
				attach_gamepad(pad, codbod_title, codbod_fixed_keyboard);
			}
			SDL_JoystickID input_pad = 0;
			switch (e.type) {
			case SDL_EVENT_GAMEPAD_BUTTON_DOWN: case SDL_EVENT_GAMEPAD_BUTTON_UP: input_pad = e.gbutton.which; break;
			case SDL_EVENT_GAMEPAD_AXIS_MOTION: input_pad = e.gaxis.which; break;
			case SDL_EVENT_GAMEPAD_SENSOR_UPDATE: input_pad = e.gsensor.which; break;
			case SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN: case SDL_EVENT_GAMEPAD_TOUCHPAD_MOTION: case SDL_EVENT_GAMEPAD_TOUCHPAD_UP:
				input_pad = e.gtouchpad.which; break;
			default: break;
			}
			if (input_pad && (!pad || input_pad != SDL_GetGamepadID(pad))) continue;
			if (input_pad && codbod_fixed_keyboard) continue;
			/* the overlay itself: always live, open or not, so it can always be reached and always
			 * closed. Opening (or re-opening by the same gamepad combo) clears whatever buttons/touch
			 * were down so the game never sees them as still held on resume. */
            const int key_event = e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat;
            const int pad_event = e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN;
            const int raw_event = e.type == SDL_EVENT_JOYSTICK_BUTTON_DOWN && cascade_raw &&
                                  SDL_GetJoystickID(cascade_raw) == e.jbutton.which;
            if (overlay_capturing_shortcut() && (key_event || pad_event || raw_event ||
                 e.type == SDL_EVENT_GAMEPAD_AXIS_MOTION)) {
                overlay_process_event(&e);
                continue;
            }
            int trigger_pressed = 0;
            if (e.type == SDL_EVENT_GAMEPAD_AXIS_MOTION &&
                ((overlay_pad_button == PBI_LTRIG && e.gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER) ||
                 (overlay_pad_button == PBI_RTRIG && e.gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER))) {
                if (e.gaxis.value < 8000) overlay_trigger_down = 0;
                if (e.gaxis.value > 22000 && !overlay_trigger_down)
                    trigger_pressed = overlay_trigger_down = 1;
            }
            if ((key_event && e.key.key == overlay_menu_key) ||
                (pad_event && e.gbutton.button == overlay_pad_button) ||
                (raw_event && e.jbutton.button == overlay_raw_button) || trigger_pressed) {
                overlay_toggle();
                if (overlay_is_open()) { buttons = 0; touch_down = 0; gamepad_touch_release(); }
                continue;
            }
			if (e.type == SDL_EVENT_KEY_UP && e.key.key == SDLK_ESCAPE) cascade_escape_captured = 0;
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_ESCAPE) {
				if (overlay_is_open()) {
					cascade_escape_captured = 1;
					if (!overlay_cancel_rebind()) overlay_close();
					continue;
				}
				if (overlay_dialog_active()) cascade_escape_captured = 1;
				overlay_bar_dismiss();
			}
			if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.gbutton.button == SDL_GAMEPAD_BUTTON_BACK) pad_back = 1;
			if (e.type == SDL_EVENT_GAMEPAD_BUTTON_UP && e.gbutton.button == SDL_GAMEPAD_BUTTON_BACK) { pad_back = 0; pad_combo_latch = 0; }
			if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e.gbutton.button == SDL_GAMEPAD_BUTTON_START) pad_start = 1;
			if (e.type == SDL_EVENT_GAMEPAD_BUTTON_UP && e.gbutton.button == SDL_GAMEPAD_BUTTON_START) { pad_start = 0; pad_combo_latch = 0; }
			if (pad_back && pad_start && !pad_combo_latch) { pad_combo_latch = 1; overlay_toggle(); if (overlay_is_open()) { buttons = 0; touch_down = 0; gamepad_touch_release(); } }
			if (e.type == SDL_EVENT_WINDOW_FOCUS_LOST) {
				pad_back = pad_start = pad_combo_latch = overlay_trigger_down = 0;
				kb_binds[KB_SPRINT].held = 0;
				cascade_escape_captured = 0;
				codbod_menu_claimed_mouse = 0;
			}
			if (e.type == SDL_EVENT_MOUSE_BUTTON_UP)
				codbod_menu_claimed_mouse &= ~SDL_BUTTON_MASK(e.button.button);
			/* exclusive while open: the menu gets every key/mouse/gamepad event instead of the game
			 * (Mosaic leaves the guest clock running) */
			if (overlay_is_open()) {
                /* The paused UI owns these events. Update Auto's source without
                 * forwarding a button or axis to the guest. */
                if(codbod_title && !overlay_dialog_active()){
                    if(e.type==SDL_EVENT_MOUSE_BUTTON_DOWN || e.type==SDL_EVENT_MOUSE_WHEEL ||
                       (e.type==SDL_EVENT_KEY_DOWN && e.key.key!=overlay_menu_key && !e.key.repeat) ||
                       (e.type==SDL_EVENT_MOUSE_MOTION && fabsf(e.motion.xrel)+fabsf(e.motion.yrel)>4))
                        kbm_auto=1;
                    if(pad && (e.type==SDL_EVENT_GAMEPAD_BUTTON_DOWN ||
                      (e.type==SDL_EVENT_GAMEPAD_AXIS_MOTION && abs((int)e.gaxis.value)>12000)))
                        kbm_auto=0;
                }
                overlay_process_event(&e); continue;
            }
			/* the save-data dialog waiting on the player (overlay_dialog_active): it has the keys and the mouse;
			 * the game is polling the dialog, not the pad */
			if (overlay_dialog_active()) { overlay_process_event(&e); continue; }
			if (codbod_menu_owns_cursor() && ((e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) ||
			    e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)) codbod_menu_cancel_request();
			/* closed: ImGui still sees the mouse (and the window's focus/enter/leave), so the menu bar can
			 * show on a hover at the top edge; a press or a move it has claimed (the pointer over the bar,
			 * a menu or the pull tab, as of the last frame drawn) never becomes a touch below. A release
			 * always falls through: letting a touch go is never wrong, and a click that began on the
			 * picture then dragged onto the bar ends as the game's (ImGui doesn't claim a drag that began
			 * outside it: its MouseDownOwned). Keys and the pad stay the game's -- the bar is pointer-only. */
			if (e.type == SDL_EVENT_MOUSE_MOTION || e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP || e.type == SDL_EVENT_MOUSE_WHEEL ||
			    e.type == SDL_EVENT_WINDOW_MOUSE_ENTER || e.type == SDL_EVENT_WINDOW_MOUSE_LEAVE || e.type == SDL_EVENT_WINDOW_FOCUS_GAINED || e.type == SDL_EVENT_WINDOW_FOCUS_LOST) {
				overlay_process_event(&e);
				if (overlay_mouse_captured() && e.type != SDL_EVENT_MOUSE_BUTTON_UP) continue;
			}
			/* a touchscreen's fingers (screen_finger). SDL also makes the first finger the mouse (which == SDL_TOUCH_MOUSEID):
			 * that stops here, after the menu bar has seen it, so a tap never fires, looks, captures the mouse or switches
			 * the input to keyboard + mouse */
			if (e.type == SDL_EVENT_FINGER_DOWN || e.type == SDL_EVENT_FINGER_MOTION || e.type == SDL_EVENT_FINGER_UP || e.type == SDL_EVENT_FINGER_CANCELED) { screen_finger(&e); continue; }
			if ((e.type == SDL_EVENT_MOUSE_MOTION && e.motion.which == SDL_TOUCH_MOUSEID) || ((e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP) && e.button.which == SDL_TOUCH_MOUSEID)) continue;
			if (e.type == SDL_EVENT_MOUSE_WHEEL && e.wheel.which != SDL_TOUCH_MOUSEID &&
			    codbod_menu_owns_cursor() && !codbod_touch_interaction_active() && !display_pstv_active()) {
				char mode[8];
				int x, y;
				if (e.wheel.y && strcmp(settings_str("input_mode", "auto", mode, sizeof mode), "pad") &&
				    mouse_to_touch(e.wheel.mouse_x, e.wheel.mouse_y, 0, &x, &y)) {
					kbm_auto = 1;
					snprintf(kbm_why, sizeof kbm_why, "the native menu wheel");
					codbod_menu_wheel(x * .5f, y * .5f,
					    e.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -e.wheel.y : e.wheel.y);
				}
				continue;
			}
			if (e.type == SDL_EVENT_MOUSE_WHEEL && codbod_title && e.wheel.which != SDL_TOUCH_MOUSEID &&
			    e.wheel.y && (gfx_codbod_qol_signals() & CODQ_PLAYING) &&
			    !codbod_menu_owns_cursor() && !codbod_touch_interaction_active() && !overlay_game_paused()) {
				if (cascade_inputs[0][PBA_TRIANGLE].kind == CAS_WHEEL) {
					wheel_switch = 1;
					kbm_auto = 1;
					snprintf(kbm_why, sizeof kbm_why, "the mouse wheel");
				}
			}
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_F12) { extern void gfxcap_request(void); gfxcap_request(); fprintf(stderr, "capture requested (F12)\n"); }
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_F1) {
                metrics_osd_cycle();
                if (codbod_title) save_window_preference("osd", metrics_osd_level());
            }
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_F5) {   /* a marker in the log: "that just happened" for a bug report (a doubled voice line, a glitch) */
				static int n; n++; extern uint64_t display_frames(void);
				fprintf(stderr, "user mark %d at frame %llu\n", n, (unsigned long long)display_frames());
				{ extern void gfx_gpu_history_save(int mark); gfx_gpu_history_save(n); }   /* and the frames before it (gfx_gpu.c: F5's frame history) */
				char b[48]; snprintf(b, sizeof b, "Mark %d at frame %llu", n, (unsigned long long)display_frames()); overlay_toast_titled("Marked in the log", b, 2.0);
			}
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_F6) {   /* a VERIFY build's 60/30 A/B capture (verify.c sets window_f6) */
				if (window_f6) window_f6(); else fprintf(stderr, "F6: the A/B capture needs the verify build (vitarecomp build <title> verify)\n");
			}
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_F9) {   /* a VERIFY build's hand-held count window (verify.c sets window_f9) */
				if (window_f9) window_f9(); else fprintf(stderr, "F9: count windows need the verify build (vitarecomp build <title> verify)\n");
			}
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_F8 && !direct_mouse_angles) raw_look_toggle();
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_F4) { extern void gfx_gpu_fsr_toggle(void); gfx_gpu_fsr_toggle(); }   /* FSR 3.1 anti-aliasing off and on, live (RECOMP_FSR: gfx_gpu.c) */
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_F7) { extern void camera_light_toggle(void); camera_light_toggle(); }   /* the rear camera's lamp (camera.c: Uncharted's hold-it-to-the-light puzzles) */
			if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat && e.key.key == SDLK_F2) { extern void gfx_gpu_render_scale_cycle(void); gfx_gpu_render_scale_cycle(); }   /* the GPU backend's internal resolution, 1x -> 2x -> ... -> 6x, from the next frame */
			if ((e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat) || e.type == SDL_EVENT_KEY_UP) {   /* the bound keys (kb_binds) */
				int i = kb_find(e.key.key), dn = e.type == SDL_EVENT_KEY_DOWN;
				if (i >= 0) {
					kb_binds[i].held = dn;
					const int action = i - KB_MOVE_RIGHT - 1;
					const int menu_override = codbod_title && codbod_menu_owns_cursor() && action >= 0 && action < PBA_N &&
					    cascade_inputs[0][action].kind != CAS_NONE;
					if (kb_binds[i].bit && !(codbod_title && i==KB_SQUARE) && !display_pstv_active()) {
						if (dn && !menu_override) buttons |= kb_binds[i].bit;
						else if (!menu_override) buttons &= ~kb_binds[i].bit;
					}
					if (dn) { kbm_used(); kbm_auto = 1; snprintf(kbm_why, sizeof kbm_why, "the key %s", SDL_GetKeyName(e.key.key)); }
				}
			}
			if (e.type == SDL_EVENT_GAMEPAD_SENSOR_UPDATE) {
				if (e.gsensor.sensor == SDL_SENSOR_ACCEL) motion_feed_accel(e.gsensor.data, e.gsensor.sensor_timestamp);
				else if (e.gsensor.sensor == SDL_SENSOR_GYRO) {
					motion_feed_gyro(e.gsensor.data, e.gsensor.sensor_timestamp);
					if (codbod_title) codbod_gyro_sample(&e.gsensor);
				}
			}
			if (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && pad && e.gbutton.which == SDL_GetGamepadID(pad))
				pad_took_input("button", e.gbutton.button);
			if (e.type == SDL_EVENT_GAMEPAD_AXIS_MOTION && pad && e.gaxis.which == SDL_GetGamepadID(pad)) {
				const int axis = e.gaxis.axis, value = e.gaxis.value;
				if (frame_mouse_mode ? kbm_auto && axis < 4 && pad_stick_active(axis, value) : abs(value) > 16000)
					pad_took_input("axis", axis);
			}
			if (!codbod_title && (e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN || e.type == SDL_EVENT_GAMEPAD_BUTTON_UP))
				pad_input(pad, e.gbutton.button, e.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN);
			if (e.type == SDL_EVENT_GAMEPAD_AXIS_MOTION && (e.gaxis.axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || e.gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)) {
				/* a trigger is pressed past ~37%, released under ~24% (no chatter at the edge) */
				const int k = e.gaxis.axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, was = ptrig[k];
				if (!was && e.gaxis.value > 12000) {
					if (frame_mouse_mode && pad && e.gaxis.which == SDL_GetGamepadID(pad))
						pad_took_input("trigger", k);
					ptrig[k] = 1;
				}
				else if (was && e.gaxis.value < 8000) ptrig[k] = 0;
				if (!codbod_title && ptrig[k] != was) pad_input(pad, PBI_LTRIG + k, ptrig[k]);
			}
			if (e.type == SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN || e.type == SDL_EVENT_GAMEPAD_TOUCHPAD_MOTION || e.type == SDL_EVENT_GAMEPAD_TOUCHPAD_UP) {
				if (codbod_title && !window_kbm_active() && codbod_touch_interaction_active()) continue;
				int f = e.gtouchpad.finger;
				if (e.gtouchpad.touchpad == 0 && f >= 0 && f < TP_FINGERS) {
					if (e.type == SDL_EVENT_GAMEPAD_TOUCHPAD_UP) { if (hold_release(&hold_tp[f])) tp_down[f] = 0; }
					else {
						if (e.type == SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN || !tp_down[f]) { tp_port[f] = rb_held; hold_down(&hold_tp[f]); }   /* the panel is chosen as the finger lands */
						float u = e.gtouchpad.x < 0 ? 0 : e.gtouchpad.x > 1 ? 1 : e.gtouchpad.x, v = e.gtouchpad.y < 0 ? 0 : e.gtouchpad.y > 1 ? 1 : e.gtouchpad.y;
						tp_x[f] = clampi((int)(u * 1920.f), 0, 1919);
						tp_y[f] = tp_port[f] ? clampi(REAR_Y0 + (int)(v * (REAR_Y1 - REAR_Y0 + 1)), REAR_Y0, REAR_Y1) : clampi((int)(v * 1088.f), 0, 1087);
						tp_down[f] = 1;
					}
				}
			}
			/* the mouse moved for real over the picture while the pad had the input (auto mode): back to keyboard +
			 * mouse, so the capture returns at once -- it used to wait for a key, the pointer loose and stopping at
			 * the window's edges after any touch of the pad (Alt still frees it; a nudge under a few points doesn't count) */
			if (!rel_on && e.type == SDL_EVENT_MOUSE_MOTION && e.motion.which != SDL_TOUCH_MOUSEID && !overlay_mouse_captured() && (fixed_mouse_look || settings_int("mouse_look", 1)) &&
			    fabsf(e.motion.xrel) + fabsf(e.motion.yrel) > 3.0f && !(SDL_GetModState() & SDL_KMOD_ALT)) { kbm_auto = 1; snprintf(kbm_why, sizeof kbm_why, "the mouse, not captured"); }
			if ((e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP) &&
			    (e.button.button == SDL_BUTTON_LEFT || e.button.button == SDL_BUTTON_RIGHT) &&
			    codbod_menu_owns_cursor() && !codbod_touch_interaction_active() && !display_pstv_active()) {
				char mb[8];
				if (strcmp(settings_str("input_mode", "auto", mb, sizeof mb), "pad")) {
					int tx, ty;
					if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
						codbod_menu_claimed_mouse |= SDL_BUTTON_MASK(e.button.button);
						if (mouse_to_touch(e.button.x, e.button.y, 0, &tx, &ty)) {
							kbm_auto = 1;
							snprintf(kbm_why, sizeof kbm_why, "the native menu cursor");
							codbod_menu_click(tx * 0.5f, ty * 0.5f, e.button.button == SDL_BUTTON_RIGHT);
						}
					}
					continue;
				}
			}
			if (rel_on && !codbod_touch_interaction_active() && (!frame_mouse_mode || window_kbm_active()) &&
			    (e.type == SDL_EVENT_MOUSE_MOTION || e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP)) {   /* captured: the look, and R / L */
				if (e.type == SDL_EVENT_MOUSE_MOTION && now_us() - rel_since_us < 60000) continue;
				if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT && gesture_wanted()) {   /* a swipe: see window_touch_gesture_hint */
					gesture_drag = 1; touch_x = 960; touch_y = 544; touch_down = 1; hold_down(&hold_mouse[0]); gesture_t0 = now_us();
					fprintf(stderr, "    touch swipe: down (mouse, a gesture window)\n"); continue;
				}
				if (gesture_drag && e.type == SDL_EVENT_MOUSE_BUTTON_UP && e.button.button == SDL_BUTTON_LEFT) {
					fprintf(stderr, "    touch swipe: up after %.0f ms, moved %d,%d\n", (now_us() - gesture_t0) / 1e3, touch_x - 960, touch_y - 544);
					gesture_drag = 0; touch_down = 0; continue;
				}
				if (gesture_drag && e.type == SDL_EVENT_MOUSE_MOTION) {   /* the touch follows the motion, 2.5 panel pixels a mouse unit (a short flick crosses a good part of the panel); the camera stays */
					touch_x = clampi(touch_x + (int)lroundf(e.motion.xrel * 2.5f), 0, 1919); touch_y = clampi(touch_y + (int)lroundf(e.motion.yrel * 2.5f), 0, 1087);
					continue;
				}
				if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT && twist_wanted() && !twist_pad) {   /* a twist: see window_touch_twist_hint */
					twist_drag = 1; twist_ang = 0; twist_place(0); twist_down = 1;
					fprintf(stderr, "    touch twist: grip (mouse)\n"); continue;
				}
				if (twist_drag && e.type == SDL_EVENT_MOUSE_BUTTON_UP && e.button.button == SDL_BUTTON_LEFT) {
					fprintf(stderr, "    touch twist: let go (mouse), turned %.0f deg\n", twist_ang * 57.29578f);
					twist_drag = 0; twist_down = 0; continue;
				}
				if (twist_drag && e.type == SDL_EVENT_MOUSE_MOTION) {   /* down turns clockwise: 0.4 degrees a mouse unit x "touch_twist_speed" */
					twist_ang += e.motion.yrel * 0.4f * (float)(M_PI / 180) * (float)settings_float("touch_twist_speed", 1.0);
					twist_place(twist_ang); continue;
				}
				if (e.type == SDL_EVENT_MOUSE_MOTION) {
					int qx = (int)lroundf(e.motion.xrel * 256.0f), qy = (int)lroundf(e.motion.yrel * 256.0f);
					if (frame_mouse_mode) frame_mouse_event(qx, qy);
					else {
						__atomic_fetch_add(&mouse_dx_q8, qx, __ATOMIC_RELAXED); __atomic_fetch_add(&mouse_dy_q8, qy, __ATOMIC_RELAXED);
						look_dx_q8 += qx; look_dy_q8 += qy;
					}
				} else {
					int dn = e.type == SDL_EVENT_MOUSE_BUTTON_DOWN;
					if (e.button.button == __atomic_load_n(&mouse_fire_button, __ATOMIC_RELAXED)) { kbm_lmb = dn; if (dn) buttons |= RTRIG; else buttons &= ~RTRIG; }
					if (e.button.button == __atomic_load_n(&mouse_aim_button, __ATOMIC_RELAXED)) { kbm_rmb = dn; if (dn) buttons |= LTRIG; else buttons &= ~LTRIG; }
				}
				continue;
			}
			int tx, ty;
			if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT &&
			    mouse_to_touch(e.button.x, e.button.y, 0, &tx, &ty) && codbod_streak_touch(&tx, &ty)) {
				touch_x = tx; touch_y = ty; touch_down = 1; hold_down(&hold_mouse[0]);
			}
			if (e.type == SDL_EVENT_MOUSE_BUTTON_UP && e.button.button == SDL_BUTTON_LEFT && hold_release(&hold_mouse[0])) touch_down = 0;
			if (e.type == SDL_EVENT_MOUSE_MOTION && touch_down && mouse_to_touch(e.motion.x, e.motion.y, 1, &tx, &ty)) { touch_x = tx; touch_y = ty; }
			/* the right button: the rear panel, at the same place on the picture (the rear panel's
			 * coordinates face the same way as the front's; it's shorter, so y clamps to its rows) */
			if (!(codbod_title && window_kbm_active()) &&
			    e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_RIGHT &&
			    mouse_to_touch(e.button.x, e.button.y, 0, &tx, &ty)) { mouse_rear_x = tx; mouse_rear_y = clampi(ty, REAR_Y0, REAR_Y1); mouse_rear_down = 1; hold_down(&hold_mouse[1]); }
			if (e.type == SDL_EVENT_MOUSE_BUTTON_UP && e.button.button == SDL_BUTTON_RIGHT && hold_release(&hold_mouse[1])) mouse_rear_down = 0;
			if (e.type == SDL_EVENT_MOUSE_MOTION && mouse_rear_down && mouse_to_touch(e.motion.x, e.motion.y, 1, &tx, &ty)) { mouse_rear_x = tx; mouse_rear_y = clampi(ty, REAR_Y0, REAR_Y1); }
			if (!cascade_custom && e.type == SDL_EVENT_GAMEPAD_AXIS_MOTION && e.gaxis.axis < 4) { pad_raw[e.gaxis.axis] = e.gaxis.value; pad_sticks(e.gaxis.axis / 2); }
		}
		{	/* keyboard + mouse, once a loop: which scheme, the capture, WASD as the left stick, the look's stand-in */
			static uint64_t last; uint64_t t = now_us(); double dt = last ? (t - last) / 1e6 : 0; last = t;
			if (dt > 0.1) dt = 0.1;
			static int loaded; if (!loaded) { loaded = 1; kb_reload(); }
			char mb[8]; const char *mode = settings_str("input_mode", "auto", mb, sizeof mb);
			int on = !strcmp(mode, "kbm") ? 1 : !strcmp(mode, "pad") ? 0 : kbm_auto;
			if (codbod_title && !pad && !strcmp(mode, "auto")) on = 1;
			const int pstv = display_pstv_active();   /* the PS TV layout is a controller's only: no keyboard-and-mouse scheme, no capture */
			if (on && pstv) { kbm_used(); on = 0; }
			publish_input_mode(on, mode);
			const int focused = win && (SDL_GetWindowFlags(win) & SDL_WINDOW_INPUT_FOCUS);
			const int game_input = focused && !overlay_is_open() && !overlay_dialog_active();
			if (codbod_title) {
				const int fixed_keyboard = !strcmp(mode, "kbm");
				if (fixed_keyboard != codbod_fixed_keyboard) {
					pad_back = pad_start = pad_combo_latch = overlay_trigger_down = 0;
					codbod_fixed_keyboard = fixed_keyboard;
					overlay_set_gamepad(fixed_keyboard ? NULL : pad);
					codbod_gamepad_light(pad, !fixed_keyboard);
					cascade_reload_pending = 1;
				}
				const int in_menu = codbod_menu_active();
				codbod_menu_direction_tick(codbod_fixed_keyboard ? NULL : pad, game_input && in_menu);
				const int haptics = !strcmp(mode,"pad") || (!strcmp(mode,"auto") && (!on || codbod_pad_haptics));
                if (codbod_rumble_trace) {
                    static int previous_gate = -1;
                    int gate = focused | (game_input << 1) | (haptics << 2) | (!!pad << 3) | (!!overlay_game_paused() << 4);
                    if (gate != previous_gate) fprintf(stderr, "rumble gate: focus=%d game=%d input=%d pad=%d paused=%d mode=%s\n",
                        focused,game_input,haptics,!!pad,!!overlay_game_paused(),mode);
                    previous_gate = gate;
                }
                codbod_rumble_tick(pad, game_input && haptics && !overlay_game_paused(), in_menu, &rumble);
				codbod_streak_target(pad, game_input && !on && !overlay_game_paused(), dt);
				const int source = on ? 0 : cascade_custom ? 2 : 1;
				cascade_tick(pad, source, game_input && !(on && pstv));
				static CodBodCutsceneHold cutscene_hold;
				static int intro_finished;
				if (in_menu) intro_finished = 1;
				const uint64_t intro = __atomic_load_n(&codbod_intro_seen, __ATOMIC_ACQUIRE);
				const uint64_t now = SDL_GetTicks();
				const int logos = !intro_finished && intro && now - intro < 1500;
				const uint64_t movie = codbod_movie_owner();
				const unsigned hold_ms = logos ? CODBOD_LOGOS_HOLD_MS : CODBOD_MOVIE_HOLD_MS;
				const int cross = (logos || movie || cutscene_hold.consume_until_release) &&
				    codbod_cutscene_cross_pressed(pad, source);
				const CodBodCutsceneSample cutscene = codbod_cutscene_sample(&cutscene_hold, logos ? 1 : movie,
				    cross, game_input && !overlay_game_paused(), now, hold_ms);
				if (logos && cutscene.completed)
					__atomic_store_n(&codbod_intro_skip, now + 250, __ATOMIC_RELEASE);
				__atomic_store_n(&codbod_cutscene_cross, cutscene.consume_cross, __ATOMIC_RELEASE);
				__atomic_store_n(&codbod_movie_skip_owner, !logos && cutscene.send_skip ? movie : 0, __ATOMIC_RELEASE);
				const int meter = (int)(1000 * cutscene.progress_ms / hold_ms);
				__atomic_store_n(&codbod_cutscene_meter, cutscene.visible ? 1 + meter : 0, __ATOMIC_RELEASE);
				if (cutscene.completed && getenv("RECOMP_CODBOD_MOVIE_TRACE"))
					fprintf(stderr, "CoD movie: %s hold completed at frame %llu\n", logos ? "intro" : "sequence",
					        (unsigned long long)display_frames());
				codbod_wheel_tick(on && cascade_inputs[0][PBA_TRIANGLE].kind == CAS_WHEEL &&
				    !pstv && game_input && !overlay_game_paused() && !in_menu &&
				    !codbod_menu_owns_cursor() && !codbod_touch_interaction_active() &&
				    (gfx_codbod_qol_signals() & CODQ_PLAYING), wheel_switch);
				const int pad_camera = game_input && !on && !overlay_game_paused() &&
					!codbod_menu_owns_cursor() && !codbod_streak_aiming;
				__atomic_store_n(&codbod_pad_camera_active, pad_camera && !in_menu, __ATOMIC_RELEASE);
				const int can_aim = pad_camera && pad_aim_sensor && (buttons & LTRIG) &&
					(gfx_codbod_qol_signals() & CODQ_PLAYING) && settings_int("gyro", 1);
				codbod_gyro_gate(can_aim);
				if (!on || !game_input) kb_binds[KB_SPRINT].held = 0;
				__atomic_store_n(&sprint_state, on ? cascade_kb_sprint : -1, __ATOMIC_RELAXED);
			}
			const int native_touch = on && game_input && codbod_touch_interaction_active();
			const int native_menu = on && !native_touch && codbod_menu_owns_cursor();
			if (codbod_title && native_menu) {
				touch_down = mouse_rear_down = 0;
				memset(hold_mouse, 0, sizeof hold_mouse);
			}
			static int had_native_touch;
			if (had_native_touch && !native_touch) { touch_down = 0; memset(&hold_mouse[0], 0, sizeof hold_mouse[0]); }
			had_native_touch = native_touch;
			int want = !native_menu && !native_touch && (on || (!frame_mouse_mode && window_raw_look() && !pstv)) &&
			           (fixed_mouse_look || settings_int("mouse_look", 1)) && game_input && !(SDL_GetModState() & SDL_KMOD_ALT);
			/* SDL's own state, not just ours: the system can drop the capture behind our back (a focus change as
			 * the window opens, say) and rel_on then claimed a capture that wasn't there -- the pointer showed,
			 * left the window and stopped tracking at its edge. Re-applied whenever the two disagree. */
			if (win && want && rel_on && !SDL_GetWindowRelativeMouseMode(win)) {
				static int said; if (!said++) fprintf(stderr, "mouse: the capture was lost -- re-applied\n");
				SDL_SetWindowRelativeMouseMode(win, true); rel_since_us = now_us();
			}
			/* RECOMP_MOUSE_DIAG=1: once a second, the capture as we, SDL and the system see it -- for a capture
			 * that holds in one game and not another (the pointer stopping at the window's edge) */
			{
				static int diag = -1; if (diag < 0) diag = getenv("RECOMP_MOUSE_DIAG") != 0;
				static uint64_t last;
				if (diag && win && now_us() - last > 1000000) {
					last = now_us();
					float gx, gy, wx, wy; SDL_GetGlobalMouseState(&gx, &gy); SDL_GetMouseState(&wx, &wy);
					int px, py, ww, wh; SDL_GetWindowPosition(win, &px, &py); SDL_GetWindowSize(win, &ww, &wh);
					fprintf(stderr, "mouse: want %d rel_on %d sdl_rel %d kbm %d raw %d focus %d fullscreen %d | global %.0f,%.0f in-window %.0f,%.0f | window %d,%d %dx%d | pending %d,%d\n",
						want, rel_on, SDL_GetWindowRelativeMouseMode(win), on, window_raw_look(), !!(SDL_GetWindowFlags(win) & SDL_WINDOW_INPUT_FOCUS),
						!!(SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN), gx, gy, wx, wy, px, py, ww, wh,
						__atomic_load_n(&mouse_dx_q8, __ATOMIC_RELAXED) / 256, __atomic_load_n(&mouse_dy_q8, __ATOMIC_RELAXED) / 256);
				}
			}
			if (want != rel_on && win) {
				if (!SDL_SetWindowRelativeMouseMode(win, want) && want) fprintf(stderr, "mouse: capture refused: %s\n", SDL_GetError());
				if (want) rel_since_us = now_us();   /* (the capture's first motion can carry the pointer's jump to the centre: dropped) */
				if (!want) { if (gesture_drag) { gesture_drag = 0; touch_down = 0; } if (twist_drag) { twist_drag = 0; twist_down = twist_pad; } if (kbm_lmb) buttons &= ~RTRIG; if (kbm_rmb) buttons &= ~LTRIG; kbm_lmb = kbm_rmb = 0; __atomic_store_n(&mouse_dx_q8, 0, __ATOMIC_RELAXED); __atomic_store_n(&mouse_dy_q8, 0, __ATOMIC_RELAXED); }
				rel_on = want;
			}
			codbod_menu_tick(native_menu && game_input);
			const int streak_pointer = on && (SDL_GetModState() & SDL_KMOD_ALT) && codbod_touch_recent(&codbod_streak_seen);
			const int use_native_cursor = !codbod_streak_aiming && (native_menu || (streak_pointer && !native_touch)) && game_input && SDL_GetMouseFocus() == win && !overlay_mouse_captured();
			if (use_native_cursor && !native_cursor_set) {
				if (!native_cursor) native_cursor = codbod_menu_make_cursor();
				if (native_cursor) native_cursor_set = SDL_SetCursor(native_cursor);
				SDL_ShowCursor();
			} else if (!use_native_cursor && native_cursor_set) {
				SDL_SetCursor(SDL_GetDefaultCursor());
				native_cursor_set = 0;
			}
			overlay_native_cursor(native_cursor_set);
			const int mouse_captured = on && want && SDL_GetWindowRelativeMouseMode(win);
			if (frame_mouse_mode) frame_mouse_capture(mouse_captured);
			__atomic_store_n(&mouse_look_active, mouse_captured, __ATOMIC_RELAXED);
#ifdef _WIN32
			/* Windows can drop the pointer's confinement behind relative mode while SDL still reports it on: a quick upward
			 * look then carried the hidden pointer out over the title bar, where it showed, and a click (fire) there started
			 * a window move that held the game still (issue 75). While captured, the pointer is confined to the middle of the
			 * window, and brought back if it's outside anyway */
			if (win && rel_on) {
				static int rw, rh; int ww, wh, px, py; SDL_GetWindowSize(win, &ww, &wh); SDL_GetWindowPosition(win, &px, &py);
				if ((!SDL_GetWindowMouseRect(win) || ww != rw || wh != rh) && ww > 8 && wh > 8) { SDL_Rect r = { ww / 4, wh / 4, ww / 2, wh / 2 }; SDL_SetWindowMouseRect(win, &r); rw = ww; rh = wh; }
				float gx, gy; SDL_GetGlobalMouseState(&gx, &gy);
				if (gx < px || gy < py || gx >= px + ww || gy >= py + wh) {
					static int said; if (!said++) fprintf(stderr, "mouse: the pointer left the window while captured -- brought back\n");
					SDL_SetWindowRelativeMouseMode(win, false); SDL_SetWindowRelativeMouseMode(win, true);
					SDL_WarpMouseInWindow(win, ww * 0.5f, wh * 0.5f); rel_since_us = now_us();
				}
			} else if (win && SDL_GetWindowMouseRect(win)) SDL_SetWindowMouseRect(win, NULL);
#endif
			tilt_section_update();
			if (dt > 0) {   /* the motion sensor's source, and the virtual pad's tilt */
				/* keyboard + mouse, or a pad without a gyro: the virtual pad; a pad with one in hand: its gyro. A change
				 * mid-section glides (motion.c) and the virtual tilt carries on from the angle the game was reading. */
				float roll;
				if (motion_use_virtual(on || !pad_gyro, &roll)) tilt = roll > TILT_MAX ? TILT_MAX : roll < -TILT_MAX ? -TILT_MAX : roll;
				float want = 0;
				if (tilt_section && !overlay_is_open()) {
					if (on) want = (float)(kb_binds[KB_MOVE_RIGHT].held - kb_binds[KB_MOVE_LEFT].held) * TILT_MAX;   /* A / D: eased toward a full tilt while held */
					else if (!pad_gyro) { float sx = (sticks[0] - 127.5f) / 127.5f; if (fabsf(sx) < 0.12f) sx = 0; want = sx * TILT_MAX; }   /* the left stick, analog */
				}
				tilt += (want - tilt) * (float)(1.0 - exp(-dt / (on ? 0.12 : 0.06)));   /* (out of a section: back to level) */
				motion_feed_virtual(tilt, SDL_GetTicksNS());   /* (dropped unless the virtual pad is the source) */
			}
			static float vx, vy;
			static int paced_look = -1;
			if (paced_look < 0) {
				const char *pace = getenv("RECOMP_CODBOD_MOUSE_PACING");
				paced_look = pace ? clampi(atoi(pace), 0, 7) : 0;
			}
			if (paced_look && (!on || !rel_on || overlay_is_open())) {
				vx = vy = 0;
				look_dx_q8 = look_dy_q8 = 0;
			}
			if (on && !overlay_is_open()) {
				int x = (kb_binds[KB_MOVE_RIGHT].held || cascade_kb_move[1]) - (kb_binds[KB_MOVE_LEFT].held || cascade_kb_move[0]);
                int y = (kb_binds[KB_MOVE_DOWN].held || cascade_kb_move[3]) - (kb_binds[KB_MOVE_UP].held || cascade_kb_move[2]);
				float k = x && y ? 0.7071f : 1.0f;
				sticks[0] = (uint8_t)lroundf(127.5f + x * k * 127.5f); sticks[1] = (uint8_t)lroundf(127.5f + y * k * 127.5f);
				/* the look's stand-in: no raw-look hook has taken the motion lately -- counts per second
				 * as a right-stick deflection (about 900 counts/s full tilt at sensitivity 1), eased over ~8 ms */
				if (frame_mouse_mode) {
					sticks[2] = sticks[3] = 128;
				} else {
					int raw = t - raw_taken_us < 300000;
					if (paced_look) {
						if (rel_on && !raw && dt > 0) {
							mouse_batch_record(display_frames(), (float)dt, look_dx_q8, look_dy_q8);
							float velocity[2] = {vx, vy};
							paced_look_step(velocity, look_dx_q8 / 256.0f, look_dy_q8 / 256.0f,
								(float)dt, window_mouse_sens(), window_mouse_invert(), paced_look);
							vx = velocity[0]; vy = velocity[1];
						} else vx = vy = 0;
					} else {
						const int use_motion = rel_on && !raw;
						float velocity[2] = {vx, vy};
						legacy_look_step(velocity, use_motion ? look_dx_q8 / 256.0f : 0, use_motion ? look_dy_q8 / 256.0f : 0,
							(float)dt, window_mouse_sens(), window_mouse_invert());
						vx = velocity[0]; vy = velocity[1];
					}
					look_dx_q8 = look_dy_q8 = 0;
					/* past the game's own radial dead zone: a slow mouse is a small deflection, which the stick
					 * curve would swallow -- start the motion at the dead zone's edge ("mouse_deadzone", the
					 * fraction of full tilt the game ignores; RECOMP_MOUSE_DEADZONE from a game's conf) */
					{
						static float dz = -1;
						if (dz < 0) {
							const char *e = getenv("RECOMP_MOUSE_DEADZONE");
							dz = (float)settings_float("mouse_deadzone", e ? atof(e) : paced_look >= 3 ? 0.22 : 0.2);
							if (paced_look >= 3) dz = fminf(1.0f, fmaxf(0.0f, dz));
						}
						const float velocity[2] = {vx, vy};
						uint8_t look[2];
						paced_look_bytes(velocity, paced_look, dz, look);
						sticks[2] = look[0]; sticks[3] = look[1];
					}
				}
			}
		}
		{	/* a gesture window: a right-stick flick swipes (see flick_down) */
			static int armed = 1; static uint64_t t0; static float fx, fy;
			if (pad && gesture_wanted() && !cur_mode && !touchpad_active() && !overlay_is_open()) {
				float ax = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTX) / 32767.f, ay = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTY) / 32767.f, mag = sqrtf(ax * ax + ay * ay);
				if (!flick_down && armed && mag > 0.6f) { flick_down = 1; armed = 0; t0 = now_us(); fx = ax / mag; fy = ay / mag; flick_x = 960; flick_y = 544; fprintf(stderr, "    touch swipe: right-stick flick %.2f,%.2f\n", fx, fy); }
				if (mag < 0.3f) armed = 1;
			}
			if (flick_down) {
				double q = (now_us() - t0) / 80000.0;
				if (q >= 1.25) flick_down = 0;   /* (held at the end a moment, then lifted) */
				else { if (q > 1) q = 1; flick_x = clampi(960 + (int)lround(fx * 450 * q), 0, 1919); flick_y = clampi(544 + (int)lround(fy * 450 * q), 0, 1087); }
			}
		}
		{	/* a twist (see window_touch_twist_hint): the sticks are two thumbs on the wheel -- a finger 400 points out from the
			 * centre at full tilt, at the centre inside a 0.15 deadzone (a stick at rest jittering the line would creep the
			 * valve: it takes the turns its way and drops the others); down past 0.35 on either stick, up below 0.2 on both */
			const int w = twist_wanted() && !overlay_is_open();
			if (!w) { twist_drag = 0; twist_pad = 0; }
			else if (pad && !cur_mode && !touchpad_active() && !twist_drag) {
				float v[2][2], mx = 0;
				for (int st = 0; st < 2; st++) {
					float ax = SDL_GetGamepadAxis(pad, st ? SDL_GAMEPAD_AXIS_RIGHTX : SDL_GAMEPAD_AXIS_LEFTX) / 32767.f;
					float ay = SDL_GetGamepadAxis(pad, st ? SDL_GAMEPAD_AXIS_RIGHTY : SDL_GAMEPAD_AXIS_LEFTY) / 32767.f;
					float m = sqrtf(ax * ax + ay * ay); if (m > mx) mx = m;
					if (m < 0.15f) ax = ay = 0; else if (m > 1) { ax /= m; ay /= m; }
					v[st][0] = ax; v[st][1] = ay;
				}
				if (!twist_pad && mx > 0.35f) { twist_pad = 1; fprintf(stderr, "    touch twist: grip (sticks)\n"); }
				else if (twist_pad && mx < 0.2f) { twist_pad = 0; fprintf(stderr, "    touch twist: let go (sticks)\n"); }
				if (twist_pad) for (int i = 0; i < 2; i++) { twist_x[i] = clampi(960 + (int)lroundf(v[i][0] * 400), 0, 1919); twist_y[i] = clampi(544 + (int)lroundf(v[i][1] * 400), 0, 1087); }
			} else twist_pad = 0;
			twist_down = twist_pad || twist_drag;
			static int was, shown;   /* the prompt, the first few valves of a session */
			if (w && !was && shown < 3) { shown++; overlay_toast_titled("Two-finger turn", window_kbm_active() ? "Hold the left button and drag down / up" : "Push both sticks out and roll them", 4.0); }
			if (!w && was) fprintf(stderr, "    touch twist: the game stopped asking for it\n");
			was = w;
		}
		{	/* "Compiling shaders": the game waiting on shader or pipeline builds -- one wait past 300 ms, or over 150 ms of the
			 * last half second in waits (a level's first load: hundreds of ~50 ms ones) -- or a big batch building in the
			 * background for over a second: a badge instead of an unexplained freeze or pop-in */
			extern void gfx_gpu_build_status(double *wait_ms, double *total_ms, int *inflight);
			double wait_ms, total_ms; int inflight; gfx_gpu_build_status(&wait_ms, &total_ms, &inflight);
			static uint64_t busy_since, win_t; static double win_total; const uint64_t t = now_us();
			if (inflight < 16) busy_since = 0; else if (!busy_since) busy_since = t;
			static int burst; if (t - win_t >= 500000) { burst = total_ms - win_total > 150; win_t = t; win_total = total_ms; }
			if (wait_ms > 300 || burst || (busy_since && t - busy_since > 1000000))
				overlay_toast_titled("Compiling shaders", "Building this area's graphics for the first time", 0.6);
		}
		{	/* the bumper cursor: either stick moves it (both add up), full deflection crossing the panel's
			 * width in about 1.3 s times the "touch_cursor_speed" setting; a small deadzone each keeps it still at rest */
			static uint64_t last; uint64_t t = now_us(); double dt = last ? (t - last) / 1e6 : 0; last = t;
			if (dt > 0.1) dt = 0.1;
			if (cur_mode && pad && !overlay_is_open()) {
				int port = cur_mode - 1;
				float vx = 0, vy = 0, sv[2][2] = {{0, 0}, {0, 0}};   /* sv: each stick's own vector, past its deadzone */
				for (int st = 0; st < 2; st++) {   /* left stick, then right */
					float ax = SDL_GetGamepadAxis(pad, st ? SDL_GAMEPAD_AXIS_RIGHTX : SDL_GAMEPAD_AXIS_LEFTX) / 32767.f;
					float ay = SDL_GetGamepadAxis(pad, st ? SDL_GAMEPAD_AXIS_RIGHTY : SDL_GAMEPAD_AXIS_LEFTY) / 32767.f;
					float mag = sqrtf(ax * ax + ay * ay);
					if (mag > 0.12f) { float k = (mag - 0.12f) / (0.88f * mag); sv[st][0] = ax * k; sv[st][1] = ay * k; vx += ax * k; vy += ay * k; if (st) cur_used_r = 1; else cur_used_l = 1; }   /* rescaled past the deadzone */
				}
				if (!cur2_on && cur_used_l && cur_used_r && !touchpad_active()) {   /* both sticks in this hold: the second cursor splits off the first */
					cur2_on = 1; cur2_x[port] = cur_x[port]; cur2_y[port] = cur_y[port];
				}
				if (cur2_on) {   /* two cursors: the left stick steers the first, the right the second, free steering (no straight-line drawing) */
					if (!touchpad_active()) {
						const double v = 1500.0 * settings_float("touch_cursor_speed", 1.0) * dt;
						cur_x[port] = clampi(cur_x[port] + (int)lround(sv[0][0] * v), 0, 1919); cur_y[port] = clampi(cur_y[port] + (int)lround(sv[0][1] * v), port ? REAR_Y0 : 0, port ? REAR_Y1 : 1087);
						cur2_x[port] = clampi(cur2_x[port] + (int)lround(sv[1][0] * v), 0, 1919); cur2_y[port] = clampi(cur2_y[port] + (int)lround(sv[1][1] * v), port ? REAR_Y0 : 0, port ? REAR_Y1 : 1087);
					}
					vx = vy = 0;   /* (the one-cursor path below moves nothing) */
				}
				float vm = sqrtf(vx * vx + vy * vy); if (vm > 1) { vx /= vm; vy /= vm; }   /* both sticks together: no faster than one at full tilt */
				/* drawing (Cross held: the touch is down), the cursor goes in straight lines along
				 * "touch_cursor_draw_directions" (16) directions: it turns when the stick has pointed into another
				 * sector for 40 ms, so a swing through the directions between is a clean corner, and a stick let
				 * back to centre turns at once. A stick steers a cursor in curves -- rounded corners, overshoot,
				 * wobble -- and drawn shapes are judged on shape alone (Uncharted's "$1" matcher: stick-traced
				 * Z's and loops scored 0.48-0.62 where a mouse's scored 0.76, 2026-10-13); straight strokes with
				 * sharp corners are what a finger draws. 0: free steering while drawing too. Aiming (Cross up)
				 * stays free either way. Fractions of a point carry over between frames, so a line at 22.5
				 * degrees stays one at any speed. */
				static int draw_dir = -1, pend_dir = -1; static double pend_t, carry_x, carry_y;
				int ndir = settings_int("touch_cursor_draw_directions", 16);
				if (!cur_down || !(vx || vy)) { draw_dir = pend_dir = -1; }
				if (!cur_down) carry_x = carry_y = 0;
				if ((vx || vy) && !touchpad_active()) {
					double v = 1500.0 * settings_float("touch_cursor_speed", 1.0) * dt, mx = vx, my = vy;
					if (cur_down && ndir >= 4) {
						double step = 2 * M_PI / ndir, mag = sqrt((double)vx * vx + (double)vy * vy);
						int sec = (int)lround(atan2(vy, vx) / step); sec = ((sec % ndir) + ndir) % ndir;
						if (draw_dir < 0) draw_dir = sec;
						if (sec == draw_dir) pend_dir = -1;
						else { if (sec != pend_dir) { pend_dir = sec; pend_t = 0; } pend_t += dt; if (pend_t >= 0.04) { draw_dir = sec; pend_dir = -1; } }
						mx = cos(draw_dir * step) * mag; my = sin(draw_dir * step) * mag;
					}
					double nx = mx * v + carry_x, ny = my * v + carry_y;
					int ix = (int)lround(nx), iy = (int)lround(ny);
					if (cur_down) { carry_x = nx - ix; carry_y = ny - iy; }
					cur_x[port] = clampi(cur_x[port] + ix, 0, 1919);
					cur_y[port] = clampi(cur_y[port] + iy, port ? REAR_Y0 : 0, port ? REAR_Y1 : 1087);
				}
			}
		}
		{	/* the menu just closed (any way: F10, Escape, a pad combo, its Resume button): the sticks moved
			 * while it had the events -- a stick let go with the menu up would otherwise stay deflected */
			static int was_open; int open = overlay_is_open() || overlay_dialog_active();   /* (the save dialog too) */
			if (open && !was_open) {
                if (codbod_title) {
                    memset(pad_raw, 0, sizeof pad_raw);
                    pad_sticks(-1);
                    mouse_dx_q8 = mouse_dy_q8 = 0;
                    __atomic_store_n(&look_dx_q8, 0, __ATOMIC_RELEASE);
                    __atomic_store_n(&look_dy_q8, 0, __ATOMIC_RELEASE);
                }
                buttons = 0; touch_down = 0; gamepad_touch_release(); for (int i = 0; i < KB_N; i++) kb_binds[i].held = 0; }   /* let go of what was held as it opened */
			if (was_open && !open) {
				kb_reload();   /* (the Controls page may have rebound keys) */
				if (codbod_title) codbod_reload_pad_look();
				if (codbod_title) publish_prompt_pad(pad);
				for (int i = 0; i < 4; i++) pad_raw[i] = pad ? SDL_GetGamepadAxis(pad, (SDL_GamepadAxis)i) : 0;
				pad_sticks(-1);
				if (!codbod_title) pad_resync(pad);
			}
			was_open = open;
		}
		if (overlay_wants_quit()) {
			extern void host_summary(const char *why); extern void gfx_gpu_quit(void);
			codbod_rumble_stop(pad, &rumble);
			if (codbod_title) codbod_gamepad_light(pad, 0);
			host_summary("window closed"); gfx_gpu_quit(); _exit(0);
		}
		if (overlay_wants_capture()) { extern void gfxcap_request(void); gfxcap_request(); fprintf(stderr, "capture requested (overlay)\n"); }


		if (!gpu) { SDL_Delay(1); continue; }
		{ extern void plat_power_set_running(int running); plat_power_set_running(!overlay_game_paused()); }   /* INSTR-31 phase 2: scoped timer resolution on pause/resume (legacy: no-op) */
		if (overlay_game_paused()) { extern void gfx_shader_prep_tick(void); gfx_shader_prep_tick(); }   /* (a paused game doesn't present: the shader warm-up steps on from here, its prep card's too) */
		if (fewer_presents && !fg_wanted()) {
			/* New game images and UI events bypass the idle redraw limit. SDL input
			 * can wake the loop immediately, with a short deadline for guest frames. */
			const uint64_t now = now_us();
			const int menu_open = overlay_is_open();
			if (menu_open != menu_was_open || (menu_open && redraw)) {
				menu_motion_until = now + 450000;
				menu_was_open = menu_open;
				redraw = 1;
			}
			const int active_ui = overlay_dialog_active() || (menu_open && !codbod_title) ||
			                      now < menu_motion_until;
			const uint64_t idle_us = active_ui ? 16667 : 33333;
			pthread_mutex_lock(&lock);
			const int pending_frame = gnew || new_frame;
			pthread_mutex_unlock(&lock);
			if (!pending_frame && !redraw && now - last_paced_us < idle_us) {
				const uint64_t left = idle_us - (now - last_paced_us);
				SDL_WaitEventTimeout(NULL, frame_ready_event ? (int)((left + 999) / 1000) : 2);
				continue;
			}
			last_paced_us = now;
		} else if (self_paced) {   /* no vsync wait paces this loop: a present once the game has a new frame, else once a refresh (menus, the overlay); spinning presented ~1200 times a second and slowed the game */
			const SDL_DisplayMode *dm = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(win));
			const uint64_t period = (uint64_t)(1e6 / (dm && dm->refresh_rate > 1 ? dm->refresh_rate : 60.0f));
			while (!__atomic_load_n(&gnew, __ATOMIC_ACQUIRE) && !__atomic_load_n(&new_frame, __ATOMIC_ACQUIRE) && now_us() - last_paced_us < period) SDL_DelayPrecise(250000);
			last_paced_us = now_us();
		}
		{	/* frame generation shows a made frame on a refresh of its own: with mailbox (Vulkan's default, self-paced above) this
			 * loop's timer drifts against the display's refresh and the made frames would land two in one refresh or none.
			 * Vsync while it is on (unless RECOMP_PRESENT_MODE asked for a mode); the start's mode again when it is off */
			static int fg_vsync = 0; int want = base_pm != SDL_GPU_PRESENTMODE_VSYNC && fg_wanted();
			if (want != fg_vsync) {
				extern void gfx_lock_enter(void), gfx_lock_leave(void);
				gfx_lock_enter();
				if (SDL_SetGPUSwapchainParameters(gpu, win, SDL_GPU_SWAPCHAINCOMPOSITION_SDR, want ? SDL_GPU_PRESENTMODE_VSYNC : base_pm)) { self_paced = !want; fg_vsync = want; }
				else fg_vsync = want;   /* (refused: leave it, don't retry every refresh) */
				gfx_lock_leave();
				fprintf(stderr, "    window: present mode %s (frame generation %s)\n", self_paced ? "mailbox" : "vsync", want ? "on" : "off");
			}
		}
		uint64_t t_blit0 = now_us();
		SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(gpu);
		if (!cmd) continue;
		uint64_t t_blit1 = now_us();   /* the swapchain wait below is vsync, not a cost metrics.c should count */
		/* this loop's frame two submits back is finished before SDL's acquire below looks at its own
		 * in-flight fence (SDL allows two frames in flight: that fence is this frame's or an older one):
		 * a locked poll of this loop's own fence for it, then the sweep that retires it from SDL's
		 * submitted list -- in SDL 3.4.16 the acquire reads, waits on and releases that fence unlocked,
		 * racing every other thread's submit, and then blocks for vsync, so it can't run under the
		 * host's lock itself; see gpulock.h. The pacing is what it was: the acquire's wait finds the
		 * fence done and blocks only in nextDrawable, for vsync, as before. */
		static SDL_GPUFence *frame_fence[3]; static int frame_fi;
		{ int k = (frame_fi + 3 - frames_in_flight) % 3;   /* the submit SDL's acquire will look at: frames_in_flight back */
		  if (frame_fence[k]) { SDL_WaitForGPUFences(gpu, true, &frame_fence[k], 1); SDL_ReleaseGPUFence(gpu, frame_fence[k]); frame_fence[k] = 0; } }
		/* this loop's SDL_GPU calls under the renderer's lock (gfx_dispatch.c), with Vulkan: SDL's Vulkan backend (3.4.16) isn't
		 * safe against this thread recording and submitting while the renderer creates, records and submits on others. With
		 * GPU transfers and snapshots on (gfx_gpu.c), which make and copy more each frame, Killzone crashed inside SDL in this
		 * thread's submit, or jumped into garbage, in 3 of 4 windowed runs; under the lock, none in 7+ (2026-10-26). Mailbox
		 * doesn't wait in the acquire, so it goes under the lock too; with vsync the acquire waits a refresh, outside it.
		 * RECOMP_WINDOW_LOCK=0|1 picks */
		extern void gfx_lock_enter(void), gfx_lock_leave(void);
		static int wlock = -1, needs_sweep;
		if (wlock < 0) {
			const char *e = getenv("RECOMP_WINDOW_LOCK"), *dv = SDL_GetGPUDeviceDriver(gpu);
			const int vulkan = dv && !strcmp(dv, "vulkan");
			wlock = e && *e ? *e != '0' : vulkan;
			/* Vulkan with a claimed window only cleans up on swapchain
			 * submissions. Keep the Metal fence workaround elsewhere. */
			needs_sweep = !vulkan;
		}
		if (wlock) gfx_lock_enter();
		if (needs_sweep) gpu_sweep(gpu);
		if (wlock && !self_paced) gfx_lock_leave();   /* (vsync: the acquire waits a refresh, outside the lock) */
		SDL_GPUTexture *swap = 0;
		uint32_t ww = 0, wh = 0;
		int got_swap = SDL_WaitAndAcquireGPUSwapchainTexture(cmd, win, &swap, &ww, &wh);
		uint64_t t_blit2 = now_us();
		if (wlock && !self_paced) gfx_lock_enter();
		if (got_swap && ww && wh) { win_pw = ww; win_ph = wh; }
		/* the frame to show, picked after the drawable wait: whatever the game flipped while this loop
		 * waited for vsync goes out now, not a refresh later */
		pthread_mutex_lock(&lock);
		int have_frame = new_frame;
		uint32_t pw = fw, ph = fh;
		SDL_GPUTransferBuffer *up_xfer = 0;
		int fresh = 0;   /* a new game frame this refresh (frame generation's cadence) */
		if (gnew) { gshow = gidx; gnew = 0; fresh = 1; }
		SDL_GPUTexture *gsrc = gshow >= 0 ? gtex[gshow] : 0; uint32_t gw = gshow >= 0 ? gtw[gshow] : 0, gh = gshow >= 0 ? gth[gshow] : 0, gl = gshow >= 0 ? gtl[gshow] : 1;
		const int fine_edge_aa = gsrc && gfine_edge_aa[gshow];
		const float airbase = gsrc ? gairbase_weight[gshow] : 0.0f;
		SDL_GPUTexture *gmvs = gshow >= 0 && ghv[gshow] ? gmv[gshow] : 0; uint32_t gmvw2 = gshow >= 0 ? gmw[gshow] : 0, gmvh2 = gshow >= 0 ? gmh[gshow] : 0;   /* (its motion: frame_gen) */
		if (have_frame && gpu && ensure_src_texture(pw, ph)) {
			void *dst = SDL_MapGPUTransferBuffer(gpu, xfer, true);
			/* the overlay goes on AFTER the game frame, into this upload copy -- never into
			 * `frame` itself (the software path's next guest-memory read overwrites it fresh
			 * anyway) and nowhere near guest memory, so RECOMP_SHOT (read straight from guest
			 * memory, elsewhere) never sees it */
			if (dst) { memcpy(dst, frame, 4 * pw * ph); if (!(overlay_draws_hud() && !osd_cpu())) metrics_osd_composite((uint8_t *)dst, pw, pw, ph); SDL_UnmapGPUTransferBuffer(gpu, xfer); up_xfer = xfer; }   /* (the ImGui HUD draws the overlay below otherwise) */
			new_frame = 0;
		}
		pthread_mutex_unlock(&lock);
		if (up_xfer) {
			SDL_GPUCopyPass *cp = SDL_BeginGPUCopyPass(cmd);
			SDL_GPUTextureTransferInfo src = { .transfer_buffer = up_xfer, .pixels_per_row = pw, .rows_per_layer = ph };
			SDL_GPUTextureRegion dst = { .texture = src_tex, .w = pw, .h = ph, .d = 1 };
			SDL_UploadToGPUTexture(cp, &src, &dst, true);
			SDL_EndGPUCopyPass(cp);
		}
		if (got_swap && swap && gsrc) gsrc = frame_gen(cmd, gsrc, gw, gh, gl, fresh, gmvs, gmvw2, gmvh2);
		if (got_swap && swap && (gsrc || src_tex)) {
			/* the 960x544-aspect frame inside the (resizable) window, in whichever aspect mode the
			 * overlay's Display page picked (present_rect, above: fit/stretch/fill) */
			uint32_t sw = gsrc ? gw : stw, sh = gsrc ? gh : sth;
			float px, py, pw2, ph2, dx, dy, dw, dh;
			present_rect((float)ww, (float)wh, (float)sw, (float)sh, &px, &py, &pw2, &ph2, &dx, &dy, &dw, &dh);
			/* Record the actual swapchain geometry after resizes when diagnosing display settings. */
			static int trace_display = -1, prev_mode = -1;
			static uint32_t prev_w, prev_h, prev_sw, prev_sh;
			if (trace_display < 0) trace_display = getenv("RECOMP_DISPLAY_TRACE") != NULL;
			if (trace_display && (ww != prev_w || wh != prev_h || sw != prev_sw || sh != prev_sh || aspect_mode != prev_mode)) {
				fprintf(stderr, "    display: %ux%u fullscreen=%d %s source=%ux%u crop=%.2f,%.2f,%.2f,%.2f dest=%.2f,%.2f,%.2f,%.2f\n",
					ww, wh, (int)!!(SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN), aspect_name(aspect_mode),
					sw, sh, px, py, pw2, ph2, dx, dy, dw, dh);
				prev_w = ww; prev_h = wh; prev_sw = sw; prev_sh = sh; prev_mode = aspect_mode;
			}
			/* a frame with mip levels (window_present_gpu): the smallest level still at least the size it is
			 * drawn at, so the last linear step shrinks by under 2x */
			uint32_t lv = 0;
			if (gsrc) while (lv + 1 < gl && ph2 / (float)(2u << lv) >= dh && pw2 / (float)(2u << lv) >= dw) lv++;
			/* FXAA and sharpening (post.c), or else the plain scaled blit */
			extern int post_present_with_edge_mode(SDL_GPUDevice *, SDL_GPUCommandBuffer *, SDL_GPUTexture *, uint32_t, uint32_t, uint32_t, float, float, float, float, SDL_GPUTexture *, SDL_GPUTextureFormat, float, float, float, float, int, float);
			if (!post_present_with_edge_mode(gpu, cmd, gsrc ? gsrc : src_tex, sw, sh, gsrc ? gl : 1, px, py, pw2, ph2,
			                                swap, SDL_GetGPUSwapchainTextureFormat(gpu, win), dx, dy, dw, dh, fine_edge_aa, airbase)) {
				SDL_GPUBlitInfo blit = {
					.source = { .texture = gsrc ? gsrc : src_tex, .mip_level = lv, .x = (Uint32)px >> lv, .y = (Uint32)py >> lv, .w = (Uint32)pw2 >> lv, .h = (Uint32)ph2 >> lv },
					.destination = { .texture = swap, .x = (Uint32)dx, .y = (Uint32)dy, .w = (Uint32)dw, .h = (Uint32)dh },
					.load_op = SDL_GPU_LOADOP_CLEAR, .clear_color = { 0, 0, 0, 1 }, .filter = SDL_GPU_FILTER_LINEAR,
				};
				SDL_BlitGPUTexture(cmd, &blit);
			}
			/* the overlay, if open, on top of the frame just blitted -- after it, on the same
			 * swapchain texture, for both the GPU-presented path (gsrc) and the software path
			 * (src_tex): see overlay_frame's own comment on why LOAD, not CLEAR */
			double dt = last_overlay_t ? (double)(t_blit0 - last_overlay_t) / 1e6 : 1.0 / 60.0;
			last_overlay_t = t_blit0;
			/* the free pointer as a touch cursor -- Alt / Option held, or a click under way -- over the picture: the
			 * bumper cursor's ring in its place (the OS arrow hidden, overlay_touch_cursor), blue on the front panel,
			 * orange on the rear (the right button), filled while pressed; over the bars or a menu, the arrow */
			int mt = 0, mtx = 0, mty = 0;
			const int campaign_mouse = codbod_title && window_kbm_active();
			const int targeting = campaign_mouse && codbod_touch_interaction_active() &&
				!codbod_menu_owns_cursor() && !overlay_dialog_active() && SDL_GetMouseFocus() == win &&
				(SDL_GetWindowFlags(win) & SDL_WINDOW_INPUT_FOCUS);
			const int touch_cursor = !codbod_streak_aiming && (!campaign_mouse || targeting);
			if (touch_cursor && !rel_on && !overlay_is_open() && !overlay_mouse_captured() &&
			    (targeting || (SDL_GetModState() & SDL_KMOD_ALT) || touch_down || mouse_rear_down)) {
				float px, py; SDL_GetMouseState(&px, &py);
				mt = mouse_to_touch(px, py, 0, &mtx, &mty);
			}
			overlay_touch_cursor(mt || codbod_streak_aiming);
			overlay_frame(cmd, swap, ww, wh, dt);
			/* the gamepad-touch markers: the bumper cursor, the touchpad's fingers, a right-button rear
			 * touch; the rear panel's rows outlined while rear touch is in play */
			OverlayMark mk[TP_FINGERS + ST_FINGERS + 7]; int nm = 0; float rear[4] = {0, 0, 0, 0};
			if (codbod_streak_aiming && !overlay_is_open() && !overlay_dialog_active()) {
				OverlayMark *mark=&mk[nm++];
				touch_to_point((int)lroundf(codbod_target_x),(int)lroundf(codbod_target_y),&mark->x,&mark->y);
				mark->rear=0; mark->kind=OVERLAY_MARK_TARGET; mark->pressed=codbod_streak_r2_blocked;
			}
			if (flick_down) { touch_to_point(flick_x, flick_y, &mk[nm].x, &mk[nm].y); mk[nm].rear = 0; mk[nm].pressed = 1; mk[nm].kind = OVERLAY_MARK_CONTACT; nm++; }
			if (twist_down) for (int i = 0; i < 2; i++) { touch_to_point(twist_x[i], twist_y[i], &mk[nm].x, &mk[nm].y); mk[nm].rear = 0; mk[nm].pressed = 1; mk[nm].kind = OVERLAY_MARK_CONTACT; nm++; }
			if (cur_mode) { touch_to_point(cur_x[cur_mode - 1], cur_y[cur_mode - 1], &mk[nm].x, &mk[nm].y); mk[nm].rear = cur_mode == 2; mk[nm].pressed = cur_down; mk[nm].kind = OVERLAY_MARK_CURSOR; nm++; }
			if (cur_mode && cur2_on) { touch_to_point(cur2_x[cur_mode - 1], cur2_y[cur_mode - 1], &mk[nm].x, &mk[nm].y); mk[nm].rear = cur_mode == 2; mk[nm].pressed = cur_down; mk[nm].kind = OVERLAY_MARK_CURSOR; nm++; }
			for (int i = 0; i < TP_FINGERS; i++) if (tp_down[i]) { touch_to_point(tp_x[i], tp_y[i], &mk[nm].x, &mk[nm].y); mk[nm].rear = tp_port[i]; mk[nm].pressed = 1; mk[nm].kind = OVERLAY_MARK_CONTACT; nm++; }
			for (int i = 0; i < ST_FINGERS; i++) if (st_down[i] && st_port[i]) { touch_to_point(st_x[i], st_y[i], &mk[nm].x, &mk[nm].y); mk[nm].rear = 1; mk[nm].pressed = 1; mk[nm].kind = OVERLAY_MARK_CONTACT; nm++; }   /* (a rear touch from the screen: the finger isn't where it lands) */
			if (mt) { touch_to_point(mtx, mouse_rear_down ? clampi(mty, REAR_Y0, REAR_Y1) : mty, &mk[nm].x, &mk[nm].y); mk[nm].rear = mouse_rear_down; mk[nm].pressed = touch_down || mouse_rear_down; mk[nm].kind = targeting && !mouse_rear_down ? OVERLAY_MARK_TARGET : OVERLAY_MARK_CURSOR; nm++; }
			else if (!campaign_mouse && mouse_rear_down) { touch_to_point(mouse_rear_x, mouse_rear_y, &mk[nm].x, &mk[nm].y); mk[nm].rear = 1; mk[nm].pressed = 1; mk[nm].kind = OVERLAY_MARK_CONTACT; nm++; }
			int rear_in_play = cur_mode == 2 || rb_held || (!campaign_mouse && mouse_rear_down);
			for (int i = 0; i < TP_FINGERS; i++) rear_in_play |= tp_down[i] && tp_port[i];
			for (int i = 0; i < ST_FINGERS; i++) rear_in_play |= st_down[i] && st_port[i];
			if (rear_in_play) { float x0, y0, x1, y1; touch_to_point(0, REAR_Y0, &x0, &y0); touch_to_point(1920, REAR_Y1 + 1, &x1, &y1); rear[0] = x0; rear[1] = y0; rear[2] = x1 - x0; rear[3] = y1 - y0; }
			static CodBodBadgeHistory badges;
			const uint32_t signals = gsrc && gshow >= 0 ? gqol[gshow] : gfx_codbod_qol_signals();
			if (!signals && (codbod_menu_active() || window_codbod_cutscene_progress() >= 0 || overlay_game_paused()))
				memset(&badges, 0, sizeof badges);
			const OverlayQolView qol = { dx, dy, dw, dh, px / sw, py / sh, pw2 / sw, ph2 / sh,
			                             codbod_display_badges(&badges, signals, now_us()) };
			/* Only the game target owns the pointer during a special interaction. */
			if (codbod_streak_aiming || targeting) {
				int count = 0;
				for (int i = 0; i < nm; ++i)
					if (mk[i].kind == OVERLAY_MARK_TARGET) mk[count++] = mk[i];
				nm = count;
				rear[2] = 0;
			}
			overlay_marks(cmd, swap, ww, wh, dt, mk, nm, rear, &qol);
		}
		frame_fence[frame_fi] = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd); frame_fi = (frame_fi + 1) % 3;   /* vsync via the swapchain paces this loop; the fence is for the poll above, frames_in_flight on */
		if (wlock) gfx_lock_leave();
		uint64_t t_blit3 = now_us();
		{	/* each newly shown GPU frame: the flip -> submit time, plus the compositor and scan-out estimate,
			 * into the automatic A/V sync's picture term (av_video_ms); RECOMP_LATENCY_LOG=1 prints the
			 * terms once a second */
			static int on = -1; if (on < 0) on = getenv("RECOMP_LATENCY_LOG") != 0;
			static int last_shown = -1; static uint64_t sum, n, mx, t_rep; static float refresh_ms = 16.7f; static uint64_t t_mode;
			if (t_blit3 - t_mode > 2000000) {   /* the display's refresh, re-read now and then (the window may move) */
				const SDL_DisplayMode *dm = SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(win));
				if (dm && dm->refresh_rate > 1) refresh_ms = 1000.0f / dm->refresh_rate;
				t_mode = t_blit3;
			}
			if (gsrc && gshow >= 0 && gshow != last_shown && gready_us[gshow]) {
				uint64_t d = t_blit3 - gready_us[gshow];
				if (d < 200000) av_video_ms += ((float)d / 1e3f + (1.5f + (float)fg_late) * refresh_ms - av_video_ms) * 0.05f;   /* (+ the refreshes frame generation shows made frames first) */
				sum += d; n++; if (d > mx) mx = d;
				if (on && t_blit3 - t_rep > 1000000) {
					extern float display_frame_period_ms(void);
					fprintf(stderr, "    latency: flip -> submit avg %.1f ms max %.1f ms over %llu frames (frames in flight %d); A/V: flip interval %.1f + after flip %.1f (refresh %.1f) - audio %.1f/%.1f -> delay %d/%d ms\n",
					        sum / 1e3 / (double)n, mx / 1e3, (unsigned long long)n, frames_in_flight, display_frame_period_ms(), av_video_ms, refresh_ms, av_audio_ms[0], av_audio_ms[1], av_applied[0], av_applied[1]);
					sum = n = mx = 0; t_rep = t_blit3;
				}
			}
			last_shown = gshow;
		}
		metrics_window_frame((t_blit1 - t_blit0) + (t_blit3 - t_blit2));   /* upload + blit/submit; (t_blit2 - t_blit1) is the vsync wait, excluded */

#ifndef RECLASSIFIED_VERSION
		char diagnostics[160];
		if (metrics_title(diagnostics, sizeof diagnostics)) {
			char title[256];
			snprintf(title, sizeof title, "%s - %s", window_title_base(), diagnostics);
			SDL_SetWindowTitle(win, title);
		}
#endif
	}
}
