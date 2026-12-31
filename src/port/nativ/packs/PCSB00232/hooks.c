#include "codbod_region.h"
#include "../../runtime/core/hooks.h"
#include "codbod_fov.h"
#include "../../runtime/ui/codbod_qol_hud.h"

static void codbod_trace_lens(const char *layer, float source, float applied) {
    static int enabled = -1;
    if (enabled < 0) enabled = getenv("RECOMP_CODBOD_FOV_DIAG") != NULL;
    if (!enabled) return;
    extern uint64_t display_frames(void);
    fprintf(stderr, "codbod fov trace: frame=%llu layer=%s authored=%.6f applied=%.6f\n",
            (unsigned long long)display_frames(), layer, source, applied);
}

static uint32_t codbod_weapon_camera;
#define CODBOD_MARK_WEAPON_CAMERA(address) (codbod_weapon_camera = (address))
/* At 0x811509b2 the engine has computed its native focal length (s3).
 * The two half-extents (s16/s17) feed both projection and frustum creation. */
void recomp_ihook_codbod_aspect(Cpu *c, int reg) {
    (void)reg;
    const uint32_t camera = c->r[4];
    if ((camera != 0x8205c8e0u && camera != codbod_weapon_camera) || !camera ||
        rdf(camera + 0x100u) != 720.0f || rdf(camera + 0x104u) != 408.0f ||
        RD32(camera + 0x118u) != 0u) return;
    extern float window_codbod_projection(void);
    const float ratio = window_codbod_projection();
    if (ratio > 1.0f) c->vfp.f[16] *= ratio;
    else if (ratio > 0.0f) c->vfp.f[17] /= ratio;
    static float last_ratio[2];
    static int trace = -1;
    if (trace < 0) trace = getenv("RECOMP_DISPLAY_TRACE") != NULL;
    const unsigned layer = camera == 0x8205c8e0u ? 0u : 1u;
    if (trace && ratio != last_ratio[layer]) {
        last_ratio[layer] = ratio;
        fprintf(stderr, "    camera: %s ratio=%.6f projection=%.6f,%.6f\n",
                layer ? "weapon" : "world", ratio,
                c->vfp.f[3] / c->vfp.f[16], c->vfp.f[3] / c->vfp.f[17]);
    }
}
#define CODBOD_TRACE_VIEWMODEL(source, applied) codbod_trace_lens("weapon", source, applied)
#include "codbod_viewmodel_hook.h"
#undef CODBOD_TRACE_VIEWMODEL
#include "codbod_kill_hook.h"
#include "codbod_player_hud.h"
#ifdef _WIN32
#define MOSAIC_PRACTICE
#endif
#include "codbod_cheat_gameplay.h"
#include "codbod_blind_stats.h"

/* Step_Walk / Step_Run animation keys. The third key here is Land. */
void recomp_ihook_codbod_local_step(Cpu *c, int reg) {
    if (reg != 0 || !c->r[5] || c->r[5] != codbod_cheat_local_player()) return;
    if ((c->r[1] == RD32(0x8198bdacu) || c->r[1] == RD32(0x8198bdb0u)) &&
        codbod_accept_step(&codbod_motion,c->r[5],display_frames()))
        codbod_combat_event('0',1);
}

/* PCSB00232 constructs menuData.specialOps.showTutorial at 0x81029048.
 * Override only the boolean argument to the menu field constructor. Leave
 * the completed-mission count and the guest's tutorial flag untouched. */
void recomp_ihook_codbod_offer_tutorial(Cpu *c, int reg) {
    if (reg != 2 || c->r[1] != CODBOD_RO(0x81831fc0u) || !settings_int("codbod_cheat_tutorial", 0)) return;
    if (codbod_cheat_env_on("RECOMP_CODBOD_CHEAT_TRACE"))
        fprintf(stderr, "codbod cheat: showTutorial=%u -> 1\n", c->r[2]);
    c->r[2] = 1;
}

/* Intro.gfx owns its transition to the title in Logos::animationEnd. Match
 * the authored Logo sprite (character 11, 260 frames) before helping its
 * currentFrame getter report the last frame. */
static _Thread_local int codbod_reading_logo_frame;

void recomp_ihook_codbod_intro_frame_owner(Cpu *c, int reg) {
    codbod_reading_logo_frame = 0;
    const uint32_t sprite = c->r[0];
    if (reg != 0 || !sprite) return;
    /* MovieClip's totalFrames getter loads this definition from the same Sprite. */
    const uint32_t definition = RD32(sprite + 0x98);
    if (!definition || RD32(definition) != CODBOD_RO(0x8190fddcu) || RD32(definition + 0x0c) != 11 ||
        RD32(definition + 0x18) != 260) return;
    extern void window_codbod_intro_seen(void);
    window_codbod_intro_seen();
    codbod_reading_logo_frame = 1;
}

void recomp_ihook_codbod_intro_frame_end(Cpu *c, int reg) {
    const int logo = codbod_reading_logo_frame;
    codbod_reading_logo_frame = 0;
    if (reg != 0 || !logo) return;
    extern int window_codbod_take_intro_skip(void);
    if (window_codbod_take_intro_skip()) c->r[0] = 260;
}

void recomp_ihook_codbod_player_tracer(Cpu *c, int reg) {
    /* r10 is the BFX effect and r7 is the next free instance. Let the native
     * no-instance branch release its lock and return an empty effect handle. */
    const uint32_t effect = c->r[10];
    if (reg != 7 || !c->r[7] || !codbod_cheat_heap_pointer(effect)) return;
    const uint32_t resource = RD32(effect + 8);
    if (!codbod_cheat_heap_pointer(resource) || RD32(resource + 8) != 9 || RD32(resource + 0x24) != effect) return;
    const uint32_t id = RD32(resource + 0x48);
    /* NSIRSRC resource IDs for Effects/projGenericTracerFP.bfx and
     * Effects/projShotgunTracerFP.bfx. Third-person effects use other IDs. */
    const int first_person = id == 0x505792a2u || id == 0x50578df6u;
    if (first_person) c->r[7] = 0;
    const char *trace = getenv("RECOMP_CODBOD_TRACER_TRACE");
    if (trace && *trace == '1')
        fprintf(stderr, "codbod shot effect: frame=%llu id=%08x %s\n", (unsigned long long)display_frames(),
                (unsigned)id, first_person ? "skip-first-person-tracer" : "spawn");
}

void recomp_ihook_codbod_world_fov(Cpu *c, int reg) {
    (void)reg;
    const uint32_t rig = 0x8205c8d0u;
    const uint32_t camera = c->r[0];
    /* The primary first-person rig writes its authored lens at +0x340.
     * Change the setter operand so its projection and culling stay in sync
     * and the next rig update still starts from the authored lens. */
    if (c->r[8] != rig || camera != rig + 0x10u ||
        (RD32(rig) & 4u) || RD32(camera + 0x118u) != 0u ||
        rdf(camera + 0x100u) != 720.0f || rdf(camera + 0x104u) != 408.0f) return;
    /* The rig rotates its camera slots. Scripted classes can reuse the same
     * rig and authored angle, so verify the active player camera object. */
    const uint32_t slot = RD32(rig + 0x398u);
    if (slot >= 16u || RD32(rig + 0x3a8u + slot * 0x280u) != 0x8205aac0u) return;

    extern unsigned codbod_take_barrel_events(void);
    unsigned blasts = codbod_take_barrel_events();
    while (blasts) {
        const unsigned batch = blasts > 32 ? 32 : blasts;
        codbod_combat_event('r', batch);
        blasts -= batch;
    }
    codbod_report_player_qol(); // Keyboard posture sampling also runs with HUD disabled.
    codbod_grant_practice_equipment(c);
    codbod_report_weapon_slots();

    const double requested = settings_float(CODBOD_FOV_KEY, CODBOD_FOV_DEFAULT);
    const float source = c->vfp.f[0];
    c->vfp.f[0] = codbod_world_fov(source, requested);
    codbod_trace_lens("world", source, c->vfp.f[0]);
}


/* Guest model score = -sqrt(distance_sq) * metric / (coefficient * constant).
 * A larger coefficient extends each authored mesh tier. The texture score
 * has its own callback and coefficient, so it never passes through this site. */
void recomp_ihook_codbod_model_lod(Cpu *c, int reg) {
    (void)reg;

    /* Verify the 1.02 callback, its current coefficient and its constant.
     * Write only the operand of the following VMUL, never guest memory. */
    if (c->r[14] != 0x81214f6bu || c->r[1] != 0x81934a7cu || c->r[2] != CODBOD_RO(0x81851694u) ||
        c->vfp.s[0] != 0x3f800000u || c->vfp.s[1] != 0x3f446f8bu) return;
    if (!isfinite(c->vfp.f[2]) || c->vfp.f[2] < 0.0f ||
        !isfinite(c->vfp.f[3]) || c->vfp.f[3] <= 0.0f) return;
    // Tier 5 asks for the closest authored mesh at every distance. The selector
    // still checks resource availability, so missing tiers use the game's fallback.
    static int tier = -1;
    if (tier < 0) {
        const char *value = getenv("RECOMP_CODBOD_MODEL_LOD");
        tier = value && *value >= '1' && *value <= '5' && !value[1] ? *value-'0' : 5;
    }
    if (tier == 5) c->vfp.f[2] = 0.0f;
    else if (tier > 1) c->vfp.f[0] *= (float[]){0,1,1.5f,2,3}[tier];
}

/* Guest texture score = (distance ratio) * 720.0 * coefficient, all POSITIVE, and
 * its consumer gates finer-tier work on score > +256.0. Multiplying the coefficient
 * operand (F > 1) recedes every finer tier's boundary ~F x; the model hook's zero
 * write would force the COARSEST tier here, never the finest. The item ladder, its
 * 5% hysteresis and the resource fallbacks stay 100% guest-owned. */
void recomp_ihook_codbod_texture_lod(Cpu *c, int reg) {
    (void)reg;

    /* RECOMP_CODBOD_TEXTURE_LOD=<F>: unset, unparsable or <= 1.0 is the exact
     * passthrough (the gate reads once, like every env knob in this file). */
    static float factor;
    static int resolved;
    if (!resolved) {
        resolved = 1;
        factor = 1.0f;
        const char *value = getenv("RECOMP_CODBOD_TEXTURE_LOD");
        if (value && *value) {
            char *end;
            const float parsed = strtof(value, &end);
            if (end != value && isfinite(parsed) && parsed > 1.0f) factor = parsed;
        }
    }
    if (factor <= 1.0f) return;

    /* Verify the 1.02 callback site: the dispatcher's return address, the texture
     * coefficient word, the 720.0 constant and the finite distance ratio. Write
     * only the operand of the following VMUL, never guest memory. */
    if (c->r[14] != 0x81214f6bu || c->r[0] != 0x81934a80u ||
        c->vfp.s[1] != 0x44340000u || c->vfp.s[2] != 0x3f800000u ||
        !isfinite(c->vfp.f[0])) return;
    c->vfp.f[2] *= factor;
}

/* In the battle movement code, dashMode bit 4 selects stick-driven sprint.
 * Read the host's held key there while keyboard input owns movement. The
 * game's speed, directional checks and restrictions still decide eligibility. */
void recomp_ihook_codbod_sprint_mode(Cpu *c, int reg) {
    const int sprint = window_kbm_sprint_state();
    if (sprint >= 0) c->r[reg] = (c->r[reg] & ~0x10u) | (sprint ? 0x10u : 0u);
}

/* Clearing dashMode selects the D-pad path. Prevent a latched D-pad dash
 * from continuing or starting a sprint while the keyboard binding is up. */
void recomp_ihook_codbod_sprint_continue(Cpu *c, int reg) {
    (void)reg;
    if (!window_kbm_sprint_state()) c->r[0] = 0;
}

void recomp_ihook_codbod_sprint_start(Cpu *c, int reg) {
    (void)reg;
    if (!window_kbm_sprint_state()) c->z = 1;
}

static int codbod_keeps_sprint_during_turn(Cpu *c) {
    return c->r[5] && window_kbm_sprint_state() != 0 && display_codbod_forward_unscoped() &&
           c->r[5] == codbod_cheat_local_player();
}

static void codbod_sprint_turn_trace(const char *branch) {
    if (codbod_cheat_env_on("RECOMP_CODBOD_SPRINT_TRACE"))
        fprintf(stderr, "codbod sprint: %s continued at frame %llu\n", branch,
                (unsigned long long)display_frames());
}

/* Preserve the native start, speed, ADS and collision checks. Only the two
 * continuation branches that compare world-space movement angles are relaxed. */
void recomp_ihook_codbod_sprint_turn_stick(Cpu *c, int reg) {
    (void)reg;
    if ((!c->c || c->z) && isfinite(c->vfp.f[2]) && isfinite(c->vfp.f[0]) &&
        codbod_keeps_sprint_during_turn(c)) {
        c->c = 1;
        c->z = 0;
        codbod_sprint_turn_trace("stick");
    }
}

void recomp_ihook_codbod_sprint_turn_dpad(Cpu *c, int reg) {
    (void)reg;
    if (c->n && isfinite(c->vfp.f[0]) && codbod_keeps_sprint_during_turn(c)) {
        c->n = 0;
        codbod_sprint_turn_trace("dpad");
    }
}

/* A turn can briefly lower measured player speed after the direction check
 * has already accepted the sprint. Skip that late veto only during a turn. */
static atomic_uint_fast64_t last_camera_turn_frame;
void recomp_ihook_codbod_sprint_turn_keep(Cpu *c, int reg) {
    (void)reg;
    const uint64_t last_turn = atomic_load_explicit(&last_camera_turn_frame, memory_order_relaxed);
    if (c->n != c->v && c->r[8] == 1u && c->r[9] == 0u &&
        isfinite(c->vfp.f[16]) && c->vfp.f[16] >= 0.f && last_turn &&
        display_frames() + 1u - last_turn <= (display_frame_rate_60() ? 8u : 4u) &&
        codbod_keeps_sprint_during_turn(c)) {
        c->n = c->v;
        codbod_sprint_turn_trace("speed check");
    }
}

static int codbod_mouse_input_selected(void) {
    static int replay = -1;
    if (replay < 0) {
        const char *value = getenv("RECOMP_CODBOD_TEST_MOUSE_AIM_ASSIST");
        replay = value && *value && strcmp(value, "0");
    }
    return window_kbm_active() || replay;
}

/* Skip consumers of the assist model's target-adjusted vector. */
void recomp_ihook_codbod_mouse_no_aim_assist(Cpu *c, int reg) {
    (void)reg;
    /* The other type checks protect model construction. This return
     * address identifies the call that reads the corrected vector. */
    if (c->r[14] != 0x8105ae2du || !codbod_mouse_input_selected()) return;
    const uint32_t assist_type = RD32(0x8198bd78u);
    if (assist_type && c->z && c->r[0] == assist_type && c->r[1] == assist_type)
        c->z = 0;
}

/* Both update methods accept the same four arguments and operate on the
 * base look fields. Redirect this dispatch without replacing the object,
 * its configuration, or its vtable. */
void recomp_ihook_codbod_plain_mouse_look(Cpu *c, int reg) {
    (void)reg;
    static int enabled = -1;
    if (enabled < 0) enabled = getenv("RECOMP_CODBOD_PLAIN_MOUSE_LOOK") != NULL;
    if (!enabled || c->r[7] != 0x8107272fu ||
        RD32(c->r[0]) != CODBOD_RO(0x818e04d0u) || !codbod_mouse_input_selected()) return;
    c->r[7] = 0x810733c7u;
}

/* volumeSound is separate from volumeDialogue and volumeMusic. This is the
 * effects setter after the profile's gain has been loaded, before the call
 * through the audio backend vtable. Leave the saved slider value untouched. */
void recomp_ihook_codbod_effects_gain(Cpu *c, int reg) {
    (void)reg;
    const char *enabled = getenv("RECOMP_CODBOD_COMBAT_AUDIO");
    if (!enabled || strcmp(enabled, "1")) return;
    float input;
    memcpy(&input, &c->vfp.s[0], sizeof input);
    if (!isfinite(input) || input < 0 || input > 1) return;
    const float default_trim = 0.65f;
    float trim = (float)settings_float("codbod_effects_gain", default_trim);
    if (!isfinite(trim)) trim = default_trim;
    if (trim < 0) trim = 0;
    if (trim > 1) trim = 1;
    float output = input * trim;
    memcpy(&c->vfp.s[0], &output, sizeof output);
    if (getenv("RECOMP_AUDIO_PADDING_TRACE"))
        fprintf(stderr, "    combat audio: effects %.3f -> %.3f\n", input, output);
}

/* User levels multiply the authored profile gain as it reaches the matching
 * mixer group. The game's own mute and its saved sliders stay effective. */
static void codbod_user_audio_gain(Cpu *c, const char *key, int channel) {
    const double level = settings_float(key, 100);
    static _Thread_local int audit = -1;
    if (audit < 0) audit = getenv("RECOMP_SETTINGS_AUDIT") != NULL;
    if (audit) {
        static _Thread_local double last[3] = {-1,-1,-1};
        if (last[channel] != level) {
            last[channel] = level;
            fprintf(stderr, "    settings: mixer %s %.1f\n", key, level);
        }
    }
    float gain;
    memcpy(&gain, &c->vfp.s[0], sizeof gain);
    if (!isfinite(level) || !isfinite(gain) || gain < 0 || gain > 1 || level >= 100) return;
    gain *= level < 0 ? 0.0f : (float)(level / 100);
    memcpy(&c->vfp.s[0], &gain, sizeof gain);
}

void recomp_ihook_codbod_user_effects_gain(Cpu *c, int reg) {
#ifdef _WIN32
    extern void mosaic_register_gain(unsigned, uint32_t, uint32_t);
    mosaic_register_gain(0, 0x8123dddcu, c->vfp.s[0]);
#endif
    recomp_ihook_codbod_effects_gain(c, reg);
    codbod_user_audio_gain(c, "codbod_audio_effects", 0);
}
void recomp_ihook_codbod_user_music_gain(Cpu *c, int reg) {
#ifdef _WIN32
    extern void mosaic_register_gain(unsigned, uint32_t, uint32_t);
    mosaic_register_gain(2, 0x8123ddf2u, c->vfp.s[0]);
#endif
    (void)reg;
    codbod_user_audio_gain(c, "codbod_audio_music", 2);
}
void recomp_ihook_codbod_user_voice_gain(Cpu *c, int reg) {
#ifdef _WIN32
    extern void mosaic_register_gain(unsigned, uint32_t, uint32_t);
    mosaic_register_gain(1, 0x8123de08u, c->vfp.s[0]);
#endif
    (void)reg;
    codbod_user_audio_gain(c, "codbod_audio_voice", 1);
}

/* r4 is the initialized output vector at both sites. Some early exits
 * reach the epilogue without running the optional aim-model comparison. */
static void codbod_trace_vector(Cpu *c, const char *phase) {
    static int enabled = -1;
    if (enabled < 0) enabled = getenv("RECOMP_CODBOD_TRACE_VECTOR") != NULL;
    if (!enabled) return;
    uint32_t dst = c->r[4];
    fprintf(stderr, "aim-vector %llu %s %08x %08x %.9g %.9g %.9g %.9g\n",
            (unsigned long long)display_frames(), phase, c->r[5], dst,
            rdf(dst), rdf(dst+4), rdf(dst+8), rdf(dst+12));
}
void recomp_ihook_codbod_vector_before(Cpu *c, int reg) {
    (void)reg;
    codbod_trace_vector(c, "before");
}
void recomp_ihook_codbod_vector_after(Cpu *c, int reg) {
    (void)reg;
    codbod_trace_vector(c, "after");
}

/* Limit the trace to the watched camera destination; the same helpers
 * also construct matrices for unrelated objects. */
#include <stdatomic.h>
static _Atomic uint32_t camera_pose_address, camera_parent_address;

static void codbod_pose_sample(const char *phase, uint32_t dst, uint32_t src) {
    if (dst != 0x8205abd8u || !getenv("RECOMP_CODBOD_TRACE_POSE")) return;
    fprintf(stderr, "camera-pose %llu %s %08x %.9g %.9g %.9g\n",
            (unsigned long long)display_frames(), phase, src,
            rdf(src), rdf(src + 4), rdf(src + 8));
}
#ifdef _WIN32
#include <windows.h>
#include <tlhelp32.h>
static void *pose_watch_host;
static int axis_watch_active;
static LONG CALLBACK pose_watch_event(EXCEPTION_POINTERS *ep) {
    CONTEXT *cx = ep->ContextRecord;
    if (ep->ExceptionRecord->ExceptionCode != EXCEPTION_SINGLE_STEP ||
        !(cx->Dr6 & 1) || cx->Dr0 != (DWORD_PTR)pose_watch_host)
        return EXCEPTION_CONTINUE_SEARCH;
    cx->Dr6 &= ~1ULL;
    uint64_t frame = display_frames();
    if (frame <= 5230) {
        float value;
        value = 0;
        if (!axis_watch_active) memcpy(&value, pose_watch_host, sizeof value);
        fprintf(stderr, "pose-store %llu %lx %llx %.9g\n",
                (unsigned long long)frame, (unsigned long)GetCurrentThreadId(),
                (unsigned long long)(cx->Rip - (uintptr_t)GetModuleHandleW(NULL)), value);
    } else cx->Dr7 &= ~1ULL;
    return EXCEPTION_CONTINUE_EXECUTION;
}
static DWORD WINAPI pose_watch_arm(void *address) {
    pose_watch_host = address;
    axis_watch_active = getenv("RECOMP_CODBOD_WATCH_AXIS") != NULL ||
                        getenv("RECOMP_CODBOD_WATCH_GAME_INPUT") != NULL ||
                        getenv("RECOMP_CODBOD_WATCH_LOOK_CHANNEL") != NULL;
    if (!AddVectoredExceptionHandler(1, pose_watch_event)) return 1;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
    if (snap == INVALID_HANDLE_VALUE) return 1;
    THREADENTRY32 e = { .dwSize = sizeof e };
    for (BOOL ok = Thread32First(snap,&e); ok; ok=Thread32Next(snap,&e)) {
        if (e.th32OwnerProcessID != GetCurrentProcessId() || e.th32ThreadID == GetCurrentThreadId()) continue;
        HANDLE t = OpenThread(THREAD_SUSPEND_RESUME|THREAD_GET_CONTEXT|THREAD_SET_CONTEXT,FALSE,e.th32ThreadID);
        if (!t) continue;
        if (SuspendThread(t) != (DWORD)-1) {
            CONTEXT c = { .ContextFlags = CONTEXT_DEBUG_REGISTERS };
            if (GetThreadContext(t,&c) && !(c.Dr7 & 3)) {
                c.Dr0 = (DWORD_PTR)address;
                c.Dr7 = (c.Dr7 & ~0xf0000ULL) | (axis_watch_active ? 0xb0001 : 0xd0001);
                SetThreadContext(t,&c);
            }
            ResumeThread(t);
        }
        CloseHandle(t);
    }
    CloseHandle(snap);
    return 0;
}
#endif
void recomp_ihook_codbod_pose_source(Cpu *c, int reg) {
    (void)reg;
    if (c->r[4] == 0x8205abd8u && getenv("RECOMP_CODBOD_TRACE_POSE"))
        atomic_store_explicit(&camera_pose_address,c->r[0],memory_order_relaxed);
#ifdef _WIN32
    static LONG armed;
    if (c->r[4] == 0x8205abd8u && display_frames() >= 4930 &&
        getenv("RECOMP_CODBOD_WATCH_POSE") && !InterlockedCompareExchange(&armed,1,0)) {
        uint32_t row_offset = getenv("RECOMP_CODBOD_WATCH_THIRD_ROW") ? 32u : 0u;
        HANDLE thread = CreateThread(NULL,0,pose_watch_arm,G(c->r[0] + row_offset),0,NULL);
        if (thread) CloseHandle(thread);
    }
#endif
    codbod_pose_sample("source", c->r[4], c->r[0]);
}
void recomp_ihook_codbod_pose_copy(Cpu *c, int reg) {
    (void)reg;
    codbod_pose_sample("copy", c->r[5], c->r[5]);
}
void recomp_ihook_codbod_pose_final(Cpu *c, int reg) {
    (void)reg;
    if (c->r[0]) codbod_pose_sample("final", c->r[4]+0x118, c->r[4]+0x118);
}

void recomp_ihook_codbod_writer_81152d44(Cpu *c, int reg) {
    (void)reg;
    uint32_t dst = c->r[4];
    if (dst && dst == atomic_load_explicit(&camera_pose_address,memory_order_relaxed))
        codbod_pose_sample("writer-81152d44", 0x8205abd8u, dst);
}

void recomp_ihook_codbod_writer_81152e5c(Cpu *c, int reg) {
    /* Follow the parent index across updates of this thread. Stop at
     * the caller-supplied pose; this is also valid for relocated arrays. */
    static _Thread_local uint32_t parents[64];
    if (getenv("RECOMP_CODBOD_TRACE_ANCESTRY")) {
        uint32_t child = c->r[4], parent = c->r[1], sp = c->r[13];
        parents[0] = atomic_load_explicit(&camera_pose_address,memory_order_relaxed);
        for (size_t n=0; n<63 && parents[n]; ++n) {
            if (child != parents[n]) continue;
            uint32_t argument = RD32(sp+0x54);
            uint32_t next = parent == argument || parent == child ? 0 : parent;
            if (parents[n+1] != next) {
                memset(parents+n+1,0,(63-n)*sizeof(parents[0]));
                parents[n+1]=next;
            }
            if (display_frames() >= 4900)
                fprintf(stderr,"pose-link %llu %zu %08x %08x arg=%08x caller=%08x local=%.8g,%.8g,%.8g parent=%.8g,%.8g,%.8g\n",
                    (unsigned long long)display_frames(),n,child,parent,argument,RD32(sp+0xbc),
                    rdf(child+32),rdf(child+36),rdf(child+40),rdf(parent+32),rdf(parent+36),rdf(parent+40));
            break;
        }
    }

    if (c->r[4] && c->r[4] == atomic_load_explicit(&camera_parent_address,memory_order_relaxed) && getenv("RECOMP_CODBOD_POSE_INPUTS")) {
        uint32_t base = c->r[1];
        fprintf(stderr,"pose-root %llu %08x %08x %08x", (unsigned long long)display_frames(),c->r[4],base,RD32(c->r[13]+0x54));
        for (int i=0;i<16;i++) fprintf(stderr," %.9g",rdf(base+4*i));
        for (int i=8;i<12;i++) fprintf(stderr," %.9g",rdf(c->r[4]+4*i));
        fputc(10,stderr);
    }
    (void)reg;
    uint32_t dst = c->r[4];
    if (dst && dst == atomic_load_explicit(&camera_pose_address,memory_order_relaxed))
    {
        atomic_store_explicit(&camera_parent_address,c->r[1],memory_order_relaxed);
        codbod_pose_sample("writer-81152e5c", 0x8205abd8u, dst);
        if (getenv("RECOMP_CODBOD_POSE_INPUTS")) {
            fprintf(stderr, "pose-parent %llu %08x %08x", (unsigned long long)display_frames(), dst, c->r[1]);
            for (int i=0; i<16; i++) fprintf(stderr," %.9g",rdf(c->r[1]+4*i));
            for (int i=8; i<12; i++) fprintf(stderr," %.9g",rdf(dst+4*i));
            fputc(10,stderr);
        }
    }
}

void recomp_ihook_codbod_writer_811531e6(Cpu *c, int reg) {
    (void)reg;
    uint32_t dst = c->r[12];
    if (dst && dst == atomic_load_explicit(&camera_pose_address,memory_order_relaxed))
    {
        codbod_pose_sample("writer-811531e6", 0x8205abd8u, dst);
        /* r1 names the 0x70-stride record whose first four rows are loaded
         * at 81153220..8115322c. Record all rows, including translation. */
        if (getenv("RECOMP_CODBOD_POSE_INPUTS")) {
            fprintf(stderr, "pose-inputs %llu %08x %08x", (unsigned long long)display_frames(), dst, c->r[1]);
            for (int i=0; i<16; i++) fprintf(stderr," %.9g",rdf(dst+4*i));
            for (int i=0; i<16; i++) fprintf(stderr," %.9g",rdf(c->r[1]+4*i));
            fprintf(stderr," %.9g %.9g\n",rdf(c->r[3]+4),rdf(c->r[3]+8));
        }
    }
}

/* Preserve a diagonal when the guest per-axis threshold discards only
 * its smaller component. Retain the game's gain on the dominant axis. */
void recomp_ihook_codbod_mouse_minor_axis(Cpu *c, int reg) {
    (void)reg;
    static int enabled = -1;
    if (enabled < 0) enabled = getenv("RECOMP_CODBOD_MINOR_AXIS") != NULL;
    uint32_t axes = c->r[4]+0x3b0u;
#ifdef _WIN32
    static LONG armed;
    if (display_frames() >= 4950 && getenv("RECOMP_CODBOD_WATCH_AXIS") &&
        !InterlockedCompareExchange(&armed, 1, 0)) {
        HANDLE thread = CreateThread(NULL, 0, pose_watch_arm, G(axes), 0, NULL);
        if (thread) CloseHandle(thread);
        fprintf(stderr, "axis-watch %08x\n", axes);
    }
#endif
    if (!enabled) return;
    float x = rdf(axes), y = rdf(axes+4);
    int dx = (int)RD8(c->r[5]+14)-128, dy = (int)RD8(c->r[5]+15)-128;
    if (getenv("RECOMP_CODBOD_TRACE_AXIS") && display_frames() >= 4900)
        fprintf(stderr,"look-axis %llu %d %d %.8g %.8g %d\n",(unsigned long long)display_frames(),dx,dy,x,y,window_mouse_look_active());
    if (!window_mouse_look_active()) return;
    if (x != 0 && y == 0 && dy && abs(dy)<abs(dx))
        wrf(axes+4,x*(float)dy/dx);
    else if (y != 0 && x == 0 && dx && abs(dx)<abs(dy))
        wrf(axes,y*(float)dx/dy);
}

void recomp_ihook_codbod_watch_game_input(Cpu *c, int reg) {
    (void)reg;
#ifdef _WIN32
    if (!getenv("RECOMP_CODBOD_WATCH_GAME_INPUT")) return;
    uint64_t frame = display_frames();
    if (frame < 4950 || frame > 5230) return;
    uint32_t buffer = RD32(c->r[4]+0x2ad8);
    if (!buffer) return;
    fprintf(stderr, "game-axes %llu %08x %.9g %.9g %.9g %.9g\n",
            (unsigned long long)frame, buffer, rdf(buffer), rdf(buffer+4),
            rdf(buffer+8), rdf(buffer+12));
    static LONG armed;
    if (!InterlockedCompareExchange(&armed, 1, 0)) {
        HANDLE thread = CreateThread(NULL,0,pose_watch_arm,G(buffer+8),0,NULL);
        if (thread) CloseHandle(thread);
    }
#endif
}

void recomp_ihook_codbod_watch_look_channel(Cpu *c, int reg) {
    (void)reg;
#ifdef _WIN32
    if (!getenv("RECOMP_CODBOD_WATCH_LOOK_CHANNEL")) return;
    uint64_t frame = display_frames();
    uint32_t channel = c->r[6];
    if (frame < 4950 || frame > 5230 || RD32(channel+8) != 1) return;
    if (getenv("RECOMP_CODBOD_WATCH_SLOT5") && c->r[5] != 5) return;
    fprintf(stderr, "look-channel %llu %u %08x %u %.9g %.9g %.9g %.9g %.9g %.9g\n",
            (unsigned long long)frame, c->r[5], channel, RD32(channel+4),
            rdf(channel+0x10), rdf(channel+0x14), rdf(channel+0x18),
            rdf(channel+0x20), rdf(channel+0x24), rdf(channel+0x28));
    static LONG armed;
    if (!InterlockedCompareExchange(&armed, 1, 0)) {
        HANDLE thread = CreateThread(NULL,0,pose_watch_arm,G(channel+0x20),0,NULL);
        if (thread) CloseHandle(thread);
    }
#endif
}

/* Capture each right-stick channel at the getter, including its
 * suppression flag and guest return address. */
void recomp_ihook_codbod_look_getter(Cpu *c, int reg) {
    (void)reg;
    static int enabled = -1;
    if (enabled < 0) enabled = getenv("RECOMP_CODBOD_TRACE_GETTER") != NULL;
    unsigned slot = c->r[1];
    if (!enabled || slot >= 6) return;
    uint32_t buffer = RD32(c->r[0] + 0x30cu);
    if (!buffer) return;
    uint32_t channel = buffer + 0x30u*slot;
    if (RD32(channel+8) != 1) return;
    fprintf(stderr, "look-getter %llu %08x %u %u %u %.9g %.9g %.9g %.9g %.9g\n",
            (unsigned long long)display_frames(), c->r[14], slot, RD32(channel+4),
            c->r[3], rdf(channel+0x10), rdf(channel+0x14),
            rdf(channel+0x18), rdf(channel+0x20), rdf(channel+0x24));
}

static int codbod_look_step_trace(void) {
    static int enabled = -1;
    if (enabled < 0) enabled = getenv("RECOMP_CODBOD_LOOK_STEP_TRACE") != NULL;
    return enabled;
}

static float codbod_mouse_look_step(float step, int captured, int fps60) {
    const float nominal = 1.0f / 60.0f;
    if (!captured || !fps60 || !isfinite(step) || step <= 0 ||
        step >= nominal * 0.90f) return step;
    /* Bound the compensation near a scripted freeze. */
    return fminf(nominal, step * 4.0f);
}

static float codbod_look_integration_step(float step) {
    static int enabled = -1;
    if (enabled < 0) enabled = getenv("RECOMP_CODBOD_LOOK_REALTIME") != NULL;
    if (!enabled) return step;
    return codbod_mouse_look_step(step, window_mouse_look_active(), display_frame_rate_60());
}

void recomp_ihook_codbod_look_gain(Cpu *c, int reg) {
    (void)reg;
    if (codbod_look_step_trace())
        fprintf(stderr, "look-gain %llu %.9g %.9g %.9g caller=%08x model=%08x\n",
                (unsigned long long)display_frames(), c->vfp.f[30], c->vfp.f[29], c->vfp.f[0], RD32(c->r[13]+0xbc), RD32(c->r[7]));
}

static _Thread_local int direct_look_tick;
static _Thread_local float direct_yaw;
static _Thread_local float gyro_yaw;
static _Thread_local float pad_yaw_gain = 1.0f;
static _Thread_local int player_camera_step;

static void codbod_mouse_angles(float dx, float dy, float sensitivity, int invert,
                               float *yaw, float *pitch) {
    const float gain = 0.045f * sensitivity;
    *yaw = -dx * gain;
    *pitch = (invert ? dy : -dy) * gain;
}

void recomp_ihook_codbod_look_horizontal_step(Cpu *c, int reg) {
    (void)reg;
    const float step = c->vfp.f[4];
    const uint32_t caller = RD32(c->r[13]+0xdc);
    const int camera = (caller == 0x810734bdu || caller == 0x81072d65u) && isfinite(step) && step > 0;
    player_camera_step = camera;
    float dx, dy;
    direct_look_tick = camera && window_take_direct_mouse_look(&dx, &dy);
    gyro_yaw = 0;
    pad_yaw_gain = 1.0f;
    float pad_pitch_gain = 1.0f;
    if (direct_look_tick) {
        float pitch;
        codbod_mouse_angles(dx, dy, window_mouse_sens(), window_mouse_invert(), &direct_yaw, &pitch);
        c->vfp.f[36] += pitch;
        if (codbod_look_step_trace())
            fprintf(stderr, "look-direct %llu %.9g %.9g %.9g %.9g\n",
                    (unsigned long long)display_frames(), dx, dy, direct_yaw, pitch);
    } else if (camera && !window_kbm_active()) {
        float pitch;
        window_codbod_pad_look_gains(&pad_yaw_gain, &pad_pitch_gain);
        window_take_codbod_gyro_aim(&gyro_yaw, &pitch);
        c->vfp.f[36] += pitch;
        if ((gyro_yaw || pitch) && codbod_look_step_trace())
            fprintf(stderr, "look-gyro %llu %.9g %.9g\n", (unsigned long long)display_frames(), gyro_yaw, pitch);
    }
    const float adjusted = direct_look_tick ? 0 : codbod_look_integration_step(step);
    /* Scale the stick's angular step after the guest response curve and
     * assistance, before its pitch limit. Gyro and the base angle stay additive. */
    c->vfp.f[4] = pad_pitch_gain == 1.0f ? adjusted : adjusted * pad_pitch_gain;
    c->vfp.f[5] = adjusted;
    if (codbod_look_step_trace())
        fprintf(stderr, "look-horizontal %llu %08x %08x %.9g %.9g %.9g %.9g %.9g %d\n",
                (unsigned long long)display_frames(), c->r[5], RD32(c->r[13]+0xdc),
                step, c->vfp.f[4], c->vfp.f[32], c->vfp.f[34], c->vfp.f[36],
                window_mouse_look_active());
}

void recomp_ihook_codbod_look_vertical_step(Cpu *c, int reg) {
    (void)reg;
    const float step = c->vfp.f[3];
    c->vfp.f[3] = codbod_look_integration_step(step);
    if (pad_yaw_gain != 1.0f && isfinite(step) && step > 0)
        c->vfp.f[3] *= pad_yaw_gain;
    c->vfp.f[2] += gyro_yaw;
    gyro_yaw = 0;
    if (direct_look_tick) {
        c->vfp.f[2] += direct_yaw;
        c->vfp.f[3] = 0;
        direct_look_tick = 0;
    }
    if (codbod_look_step_trace())
        fprintf(stderr, "look-vertical %llu %08x %.9g %.9g %.9g %.9g %.9g\n",
                (unsigned long long)display_frames(), c->r[5], step, c->vfp.f[3],
                c->vfp.f[23], c->vfp.f[24], c->vfp.f[2]);
}

void recomp_ihook_codbod_look_result(Cpu *c, int reg) {
    (void)reg;
    if (player_camera_step) {
        static _Thread_local uint32_t last_model;
        static _Thread_local uint64_t last_sample;
        static _Thread_local float last_yaw, last_pitch;
        const uint32_t model = c->r[5];
        const uint64_t frame = display_frames() + 1u;
        const float pitch = rdf(model + 8u), yaw = rdf(model + 0x10u);
        if (isfinite(yaw) && isfinite(pitch)) {
            if (model == last_model && frame - last_sample <= 2u &&
                (fabsf(remainderf(yaw - last_yaw, 360.f)) > .1f || fabsf(pitch - last_pitch) > .1f))
                atomic_store_explicit(&last_camera_turn_frame, frame, memory_order_relaxed);
            last_model = model;
            last_sample = frame;
            last_yaw = yaw;
            last_pitch = pitch;
        }
        player_camera_step = 0;
    }
    if (codbod_look_step_trace())
        fprintf(stderr, "look-result %llu %08x %.9g %.9g\n",
                (unsigned long long)display_frames(), c->r[5],
                rdf(c->r[5]+8), rdf(c->r[5]+0x10));
}

static int codbod_suppress_mouse_targeting(void) {
    static int enabled = -1;
    if (enabled < 0) enabled = getenv("RECOMP_CODBOD_MOUSE_NO_TARGETING") != NULL;
    return enabled && codbod_mouse_input_selected();
}

/* The assisted update also carries the camera's pitch to the player. Keep
 * that update and gate the branches that select and interpolate a target. */
void recomp_ihook_codbod_skip_aim_snap(Cpu *c, int reg) {
    (void)reg;
    if (codbod_suppress_mouse_targeting()) c->z = 1;
}
void recomp_ihook_codbod_skip_aim_tracking(Cpu *c, int reg) {
    (void)reg;
    if (codbod_suppress_mouse_targeting()) c->r[0] = 0;
}
void recomp_ihook_codbod_skip_aim_target_reuse(Cpu *c, int reg) {
    (void)reg;
    if (codbod_suppress_mouse_targeting()) c->r[0] = 0;
}
void recomp_ihook_codbod_skip_aim_blend(Cpu *c, int reg) {
    (void)reg;
    if (codbod_suppress_mouse_targeting()) c->r[0] &= ~2u;
}

#include "codbod_bound_text.h"
