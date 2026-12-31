/* Included beside the SDL window's bindings so the same physical input reaches
 * the normal Vita button, analog stick, or touch panel dispatch. */
enum CascadeKind { CAS_NONE, CAS_OFF, CAS_KEY, CAS_MOUSE, CAS_PAD, CAS_AXIS, CAS_RAW_BUTTON, CAS_RAW_AXIS, CAS_WHEEL };
typedef struct { enum CascadeKind kind; int index, sign; } CascadeInput;
static CascadeInput cascade_inputs[3][CAS_COUNT];
static uint64_t cascade_prompt_inputs[3][CAS_COUNT];
static int cascade_prompt_custom;
static int cascade_escape_captured;
static int cascade_axis[3], cascade_reload_pending;
static int cascade_held[CAS_COUNT], cascade_stick_active, cascade_active_source=-1;
enum { CASCADE_REAR_CONTACT = CAS_DIR-CAS_TOUCH, CASCADE_TARGET_CONTACT, CASCADE_CONTACT_COUNT };
static int cascade_contact[CASCADE_CONTACT_COUNT];
static int cascade_rear_active;
static int cascade_breath_latched, cascade_throwback_claimed;
enum CascadeGrenadeState {
    CAS_GRENADE_WAIT_RELEASE, CAS_GRENADE_READY, CAS_GRENADE_TAP,
    CAS_GRENADE_RETURN_PENDING, CAS_GRENADE_RETURN_SENT
};
static enum CascadeGrenadeState cascade_grenade_state;
static uint64_t cascade_grenade_start;
static uint64_t cascade_scope_until, cascade_breath_start, cascade_interact_until;
static uint64_t cascade_square_start, cascade_reload_until;
static int cascade_square_held, cascade_hold_sent;
enum { CASCADE_HOLD_US = 175000, CASCADE_RELOAD_TAP_US = 75000 };
static int cascade_tx[CASCADE_CONTACT_COUNT],cascade_ty[CASCADE_CONTACT_COUNT];
static TouchHold cascade_hold[CASCADE_CONTACT_COUNT];
static pthread_mutex_t cascade_touch_lock=PTHREAD_MUTEX_INITIALIZER;
static SDL_Joystick *cascade_raw;
static uint64_t cascade_scan_time;

static CascadeInput cascade_parse(const char *v,int source) {
    CascadeInput in={CAS_NONE,0,1};
    if (!v || !*v || !strcmp(v,"none")) return in;
    if (!strcmp(v,"disabled")) { in.kind=CAS_OFF; return in; }
    if (source==0) {
        if (!strncmp(v,"mouse",5)) {
            int btn=atoi(v+5); if (btn>=1 && btn<=5) { in.kind=CAS_MOUSE; in.index=btn; }
        } else {
            SDL_Keycode key=SDL_GetKeyFromName(v);
            if (key!=SDLK_UNKNOWN) { in.kind=CAS_KEY; in.index=SDL_GetScancodeFromKey(key,NULL); }
        }
        return in;
    }
    int id=pb_input_parse(v);
    if (id>=0) { in.kind=CAS_PAD; in.index=id; return in; }
    const char *p;
    if (!strncmp(v,"axis",4)) { in.kind=CAS_AXIS; p=v+4; }
    else if (source==2 && !strncmp(v,"rawaxis",7)) { in.kind=CAS_RAW_AXIS; p=v+7; }
    else if (source==2 && !strncmp(v,"button",6)) { in.kind=CAS_RAW_BUTTON; p=v+6; }
    else return in;
    char *end;
    long idx=strtol(p,&end,10);
    if (idx<0 || idx>(in.kind==CAS_RAW_BUTTON?127:in.kind==CAS_AXIS?3:31)
        || *p<'0' || *p>'9' || (in.kind==CAS_RAW_BUTTON?*end!=0:
        ((*end!='+' && *end!='-') || end[1]!=0))) {
        in.kind=CAS_NONE; return in;
    }
    in.index=(int)idx; in.sign=*end=='-'?-1:1;
    return in;
}
static uint64_t cascade_prompt_value(CascadeInput input, const char *binding) {
    if (input.kind==CAS_KEY) return prompt_key_cap(SDL_GetKeyFromName(binding));
    if (input.kind==CAS_WHEEL) return PROMPT_MOUSE_WHEEL_BOTH;
    if (input.kind==CAS_MOUSE) {
        static const uint8_t styles[]={0,PROMPT_MOUSE_LEFT,PROMPT_MOUSE_MIDDLE,PROMPT_MOUSE_RIGHT,
            PROMPT_MOUSE_X1,PROMPT_MOUSE_X2};
        return styles[input.index];
    }
    if (input.kind==CAS_NONE) return 0;
    return ((uint64_t)input.kind<<24) | ((uint64_t)input.index<<16) | (input.sign>0?1u:0u)<<8;
}

static uint64_t cascade_prone_hint;
PromptIcon window_codbod_bound_icon(int action) {
    if (action<0 || action>=CAS_COUNT) return (PromptIcon){0};
    const int source=window_kbm_active()?0:__atomic_load_n(&cascade_prompt_custom,__ATOMIC_ACQUIRE)?2:1;
    if (!source && action==PBA_CIRCLE && !codbod_menu_owns_cursor() &&
        now_us()<__atomic_load_n(&cascade_prone_hint,__ATOMIC_RELAXED)) action=CAS_PRONE;
    if (source && action==CAS_THROWBACK) action=CAS_LETHAL;
    const uint64_t value=__atomic_load_n(&cascade_prompt_inputs[source][action],__ATOMIC_ACQUIRE);
    if (action==CAS_INTERACT && !value) return window_codbod_bound_icon(PBA_SQUARE);
    if (!source && (value&255u)) return prompt_icon_from_cap(value);
    if (source && value) {
        const int kind=(int)(value>>24),index=(int)((value>>16)&255u);
        const char sign=value&256u?'+':'-';
        if (kind==CAS_PAD) return prompt_pad_icon(index,-1,1);
        PromptIcon icon={.style=PROMPT_KEY};
        if (kind==CAS_RAW_BUTTON) snprintf(icon.label,sizeof icon.label,"B%d",index+1);
        else if (kind==CAS_RAW_AXIS) snprintf(icon.label,sizeof icon.label,"AX%d%c",index+1,sign);
        else if (kind==CAS_AXIS) snprintf(icon.label,sizeof icon.label,"%c%c%c",index<2?'L':'R',index%2?'Y':'X',sign);
        return icon.label[0]?icon:(PromptIcon){0};
    }
    if (action>=PBA_N || source==2) return (PromptIcon){0};
    return window_codbod_prompt_icon(action,1);
}

static void cascade_reload(void) {
    char value[80];
    cascade_custom=cascade_custom_selected();
    __atomic_store_n(&cascade_prompt_custom,cascade_custom,__ATOMIC_RELEASE);
    for (int s=0; s<3; s++) {
        cascade_axis[s]=0;
        for (int i=0; i<CAS_COUNT; i++) {
            char key[64]; cascade_key(key,sizeof key,s,i);
            const char *binding=settings_str(key,"none",value,sizeof value);
            CascadeInput input=s==0 && i==PBA_TRIANGLE && !strcmp(binding,"wheel") ?
                (CascadeInput){CAS_WHEEL,0,1} : cascade_parse(binding,s);
            if (i==CAS_PRONE) {
                if (s) input=(CascadeInput){0};
                else if (input.kind==CAS_NONE) { strcpy(value,"Z"); input=cascade_parse(value,0); }
            }
            if (s && input.kind==CAS_NONE && i==CAS_BREATH) input=cascade_parse("rightstick",s);
            if (s==0 && input.kind==CAS_NONE && (i==PBA_SQUARE || i==CAS_SPRINT)) {
                const int kb=i==PBA_SQUARE?KB_SQUARE:KB_SPRINT;
                const SDL_Keycode keycode=kb_binds[kb].kc;
                if (keycode!=SDLK_UNKNOWN) {
                    input=(CascadeInput){CAS_KEY,SDL_GetScancodeFromKey(keycode,NULL),1};
                    snprintf(value,sizeof value,"%s",SDL_GetKeyName(keycode));
                }
            }
            if (s==0 && i==CAS_BREATH && input.kind==CAS_NONE) {
                cascade_inputs[s][i]=cascade_inputs[s][CAS_SPRINT];
                __atomic_store_n(&cascade_prompt_inputs[s][i],
                    __atomic_load_n(&cascade_prompt_inputs[s][CAS_SPRINT],__ATOMIC_RELAXED),__ATOMIC_RELEASE);
                continue;
            }
            cascade_inputs[s][i]=input;
            __atomic_store_n(&cascade_prompt_inputs[s][i],cascade_prompt_value(input,value),__ATOMIC_RELEASE);
            if (input.kind!=CAS_NONE && i>=CAS_DIR && i<CAS_SPRINT) cascade_axis[s]=1;
        }
    }
    cascade_reload_pending=1;
}
static void cascade_raw_device(SDL_Gamepad *pad) {
    if (cascade_raw && (!SDL_JoystickConnected(cascade_raw) || !cascade_custom)) {
        SDL_CloseJoystick(cascade_raw); cascade_raw=NULL;
        cascade_reload_pending=1;
    }
    if (!cascade_custom || cascade_raw || now_us()<cascade_scan_time) return;
    cascade_scan_time=now_us()+500000;
    int count=0; SDL_JoystickID *ids=SDL_GetJoysticks(&count);
    for (int i=0;i<count && !cascade_raw;i++)
        if (!SDL_IsGamepad(ids[i])) cascade_raw=SDL_OpenJoystick(ids[i]);
    if (!cascade_raw && pad) cascade_raw=SDL_OpenJoystick(SDL_GetGamepadID(pad));
    SDL_free(ids);
    if (cascade_raw) cascade_reload_pending=1;
}
static float cascade_sample(CascadeInput in, SDL_Gamepad *pad,const bool *keys,int keycount,Uint32 mouse) {
    switch(in.kind) {
    case CAS_KEY:
        return in.index!=(int)overlay_menu_scan && keys && in.index>=0 && in.index<keycount && keys[in.index] &&
            !(in.index == SDL_SCANCODE_ESCAPE && cascade_escape_captured) ? 1.f : 0.f;
    case CAS_MOUSE: return (mouse & SDL_BUTTON_MASK(in.index)) ? 1.f:0.f;
    case CAS_PAD:
        if (!pad || in.index<0 || in.index==overlay_pad_button) return 0;
        if (in.index==PBI_LTRIG || in.index==PBI_RTRIG) return SDL_GetGamepadAxis(pad,in.index==PBI_LTRIG?
            SDL_GAMEPAD_AXIS_LEFT_TRIGGER:SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)/32767.f;
        return SDL_GetGamepadButton(pad,(SDL_GamepadButton)in.index)?1.f:0.f;
    case CAS_AXIS: return pad?fmaxf(0,(SDL_GetGamepadAxis(pad,(SDL_GamepadAxis)in.index)/32768.f)*in.sign):0;
    case CAS_RAW_BUTTON: return in.index!=overlay_raw_button && cascade_raw && in.index<SDL_GetNumJoystickButtons(cascade_raw) && SDL_GetJoystickButton(cascade_raw,in.index)?1.f:0.f;
    case CAS_RAW_AXIS: return cascade_raw && in.index<SDL_GetNumJoystickAxes(cascade_raw)?
        fmaxf(0,(SDL_GetJoystickAxis(cascade_raw,in.index)/32768.f)*in.sign):0;
    default: return 0;
    }
}
static const int cascade_widget[]={CODBOD_TACTICAL,CODBOD_LETHAL,CODBOD_KNIFE,CODBOD_STREAK_BUTTON};
static const uint32_t cascade_signal[]={CODQ_TACTICAL,CODQ_LETHAL,CODQ_KNIFE,CODQ_STREAK};
static void cascade_press_touch(int slot, int down, int x, int y) {
    pthread_mutex_lock(&cascade_touch_lock);
    if (down) {
        cascade_tx[slot]=x; cascade_ty[slot]=y;
        hold_down(&cascade_hold[slot]); cascade_contact[slot]=1;
    } else if (cascade_contact[slot] && hold_release(&cascade_hold[slot])) cascade_contact[slot]=0;
    pthread_mutex_unlock(&cascade_touch_lock);
}
static void cascade_collect(int port,int *keys,int *xs,int *ys,int max,int *n) {
    pthread_mutex_lock(&cascade_touch_lock);
    for (int i=0;i<CASCADE_CONTACT_COUNT && *n<max;i++) if (port==(i==CASCADE_REAR_CONTACT) && cascade_contact[i]) {
        keys[*n]=40+i; xs[*n]=cascade_tx[i]; ys[*n]=cascade_ty[i]; (*n)++;
        if (hold_due(&cascade_hold[i])) cascade_contact[i]=0;
    }
    pthread_mutex_unlock(&cascade_touch_lock);
}

static float codbod_target_x=960, codbod_target_y=544;

static void codbod_streak_target(SDL_Gamepad *pad, int enabled, double elapsed) {
    static int was_trigger, committed;
    static uint64_t release_at;
    const int trigger=pad && SDL_GetGamepadAxis(pad,SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)>(was_trigger?8000:12000);
    const int targeting=enabled && pad && codbod_touch_interaction_active();
    if (!trigger) codbod_streak_r2_blocked=0;
    if (targeting && !codbod_streak_aiming)
        for (int i=0;i<TP_FINGERS;i++) tp_down[i]=0;
    if (!targeting && codbod_streak_aiming) pad_sticks(1);
    if (!targeting || !codbod_streak_aiming) {
        codbod_target_x=960; codbod_target_y=544;
        if (!targeting && release_at) cascade_press_touch(CASCADE_TARGET_CONTACT,0,0,0);
        release_at=0; committed=0;
    }
    if (targeting) {
        /* The untransformed map covers x=224..736 and y=16..528 at 960x544. */
        const float x=SDL_GetGamepadAxis(pad,SDL_GAMEPAD_AXIS_RIGHTX)/32768.f;
        const float y=SDL_GetGamepadAxis(pad,SDL_GAMEPAD_AXIS_RIGHTY)/32768.f;
        const float length=hypotf(x,y);
        if (!committed && length>.16f) {
            char value[32];
            const char *speed_key=cascade_custom?"padbind_cascade_custom_touch_speed":"padbind_cascade_touch_speed";
            const char *speed=settings_str(speed_key,"inherit",value,sizeof value);
            const float scale=(float)(!strcmp(speed,"inherit")?settings_float("touch_cursor_speed",1):atof(speed));
            const float step=(float)elapsed*900*fmaxf(.25f,fminf(3,scale))*(fminf(length,1)-.16f)/(.84f*length);
            codbod_target_x=fmaxf(448,fminf(1471,codbod_target_x+x*step));
            codbod_target_y=fmaxf(32,fminf(1055,codbod_target_y+y*step));
        }
        if (trigger) codbod_streak_r2_blocked=1;
        if (trigger && !was_trigger && codbod_streak_aiming && !committed) {
            /* The guest asks for touch-and-hold. One R2 press supplies a timed hold. */
            cascade_press_touch(CASCADE_TARGET_CONTACT,1,(int)lroundf(codbod_target_x),(int)lroundf(codbod_target_y));
            committed=1; release_at=now_us()+500000;
        }
        if (release_at && now_us()>=release_at) {
            cascade_press_touch(CASCADE_TARGET_CONTACT,0,0,0);
            release_at=0;
        }
        if (!trigger && !release_at) committed=0;
    }
    codbod_streak_aiming=targeting;
    was_trigger=trigger;
}

static int cascade_manages_square(int source) {
    return source!=1 || cascade_inputs[source][PBA_SQUARE].kind!=CAS_NONE ||
           cascade_inputs[source][CAS_INTERACT].kind!=CAS_NONE;
}

static int cascade_same_input(CascadeInput a,CascadeInput b) {
    return a.kind==b.kind && a.index==b.index && a.sign==b.sign;
}

static int cascade_input_claimed(CascadeInput input, CascadeInput claimed) {
    return cascade_same_input(input,claimed) ||
        (input.kind==CAS_PAD && input.index==PBI_RTRIG && codbod_streak_r2_blocked);
}

static int cascade_controller_grenade(float value, int playing, int prompt, uint64_t now,
                                      int touch_x, int touch_y) {
    if (!playing) {
        cascade_grenade_state=CAS_GRENADE_WAIT_RELEASE;
        return 0;
    }
    if (value<=.3f) {
        cascade_grenade_state=CAS_GRENADE_READY;
        return 0;
    }
    switch (cascade_grenade_state) {
    case CAS_GRENADE_WAIT_RELEASE:
    case CAS_GRENADE_RETURN_SENT:
        return 1;
    case CAS_GRENADE_TAP:
        return 0;
    case CAS_GRENADE_READY:
        if (value<=.55f) return 0;
        if (!prompt) {
            cascade_grenade_state=CAS_GRENADE_TAP;
            return 0;
        }
        cascade_grenade_state=CAS_GRENADE_RETURN_PENDING;
        cascade_grenade_start=now;
        return 1;
    case CAS_GRENADE_RETURN_PENDING:
        if (!prompt) cascade_grenade_state=CAS_GRENADE_WAIT_RELEASE;
        else if (now-cascade_grenade_start>=CASCADE_HOLD_US) {
            const int slot=CAS_THROWBACK-CAS_TOUCH;
            cascade_press_touch(slot,1,touch_x,touch_y);
            cascade_press_touch(slot,0,0,0);
            cascade_grenade_state=CAS_GRENADE_RETURN_SENT;
        }
        return 1;
    }
    return 0;
}

static int cascade_hold_ready(int pressed, uint64_t now, uint64_t *start) {
    if (!pressed) {
        *start=0;
        return 0;
    }
    if (!*start) *start=now;
    return now-*start>=CASCADE_HOLD_US;
}

static void cascade_square_tick(int source,SDL_Gamepad *pad,const bool *keys,int count,Uint32 mouse,
                                int playing,int can_interact, CascadeInput claimed) {
    CascadeInput reload=cascade_inputs[source][PBA_SQUARE];
    if (source==1 && reload.kind==CAS_NONE) reload=(CascadeInput){CAS_PAD,pbind.in[PBA_SQUARE],1};
    CascadeInput interact=cascade_inputs[source][CAS_INTERACT];
    if (interact.kind==CAS_NONE) interact=reload;
    const uint64_t now=now_us();
    const int pressed=!cascade_input_claimed(reload,claimed) &&
        cascade_sample(reload,pad,keys,count,mouse)>(cascade_square_held?.3f:.55f);
    int down=pressed;
    if (playing) {
        const int shared=cascade_same_input(reload,interact);
        const int interact_pressed=shared ? pressed :
            !cascade_input_claimed(interact,claimed) &&
            cascade_sample(interact,pad,keys,count,mouse)>(cascade_square_start?.3f:.55f);
        const int reload_tap=shared ? !pressed && cascade_square_start && !cascade_hold_sent &&
            now-cascade_square_start<CASCADE_HOLD_US :
            pressed && !cascade_square_held;
        const int held=cascade_hold_ready(interact_pressed,now,&cascade_square_start);
        /* A long Square press in an empty context still reloads in the guest. */
        if (source==0) down=held && (can_interact || cascade_hold_sent);
        else down=held;
        if (down) cascade_reload_until=0;
        else if (reload_tap) cascade_reload_until=now+CASCADE_RELOAD_TAP_US;
        cascade_hold_sent=down;
    } else {
        cascade_reload_until=0;
        cascade_square_start=0;
        cascade_hold_sent=0;
    }
    cascade_square_held=pressed;
    __atomic_store_n(&cascade_square,down || now<cascade_reload_until ? SQUARE : 0,__ATOMIC_RELAXED);
}

#include "codbod_prone.h"
static CodBodProne cascade_prone;
static void cascade_tick(SDL_Gamepad *pad,int source,int active) {
    cascade_raw_device(pad);
    int reset=cascade_reload_pending || source!=cascade_active_source || !active;
    if (reset) {
        for (int i=0;i<PBA_N;i++) if (cascade_held[i]) cascade_dispatch_button(pad,i,0);
        memset(cascade_held,0,sizeof cascade_held);
        __atomic_store_n(&cascade_square,0,__ATOMIC_RELAXED);
        cascade_prone=(CodBodProne){0};
        __atomic_store_n(&cascade_prone_hint,0,__ATOMIC_RELAXED);
        __atomic_store_n(&cascade_prone_button,0,__ATOMIC_RELAXED);
        cascade_square_held=cascade_hold_sent=cascade_rear_active=cascade_breath_latched=cascade_throwback_claimed=0;
        cascade_grenade_state=CAS_GRENADE_WAIT_RELEASE;
        cascade_reload_until=cascade_square_start=cascade_scope_until=cascade_breath_start=cascade_interact_until=0;
        memset(cascade_kb_move,0,sizeof cascade_kb_move); cascade_kb_sprint=0;
        if (cascade_stick_active) { memset(pad_raw,0,sizeof pad_raw); pad_sticks(-1); cascade_stick_active=0; }
        if (cascade_active_source!=-1) {
            pthread_mutex_lock(&cascade_touch_lock);
            memset(cascade_contact,0,sizeof cascade_contact);
            pthread_mutex_unlock(&cascade_touch_lock);
        }
        cascade_active_source=active?source:-1; cascade_reload_pending=0;
    }
    if (!active) return;
    int keycount=0; const bool *keys=SDL_GetKeyboardState(&keycount);
    const Uint32 mouse=SDL_GetMouseState(NULL,NULL) & ~codbod_menu_claimed_mouse;
    const uint32_t signals=gfx_codbod_qol_signals();
    const uint64_t now=now_us();
    const int menu=codbod_menu_owns_cursor();
    const int playing=(signals&CODQ_PLAYING) && !menu;
    if (menu) cascade_interact_until=0;
    else if (signals&CODQ_INTERACT) cascade_interact_until=now+100000;
    const CascadeInput lethal=cascade_inputs[source][CAS_LETHAL];
    CascadeInput throwback=source ? lethal : cascade_inputs[0][CAS_THROWBACK];
    if (throwback.kind==CAS_NONE) throwback=lethal;
    int throwback_x=0,throwback_y=0;
    const int can_throwback=playing && gfx_codbod_throwback_touch(&throwback_x,&throwback_y);
    const float throwback_value=cascade_sample(throwback,pad,keys,keycount,mouse);
    CascadeInput claimed={CAS_NONE,0,0};
    if (source) {
        if (cascade_controller_grenade(cascade_input_claimed(throwback,claimed)?0:throwback_value,
                                       playing,can_throwback,now,throwback_x,throwback_y)) claimed=throwback;
    } else if (throwback_value<=(cascade_held[CAS_THROWBACK]?.3f:.55f)) cascade_throwback_claimed=0;
    else if (!cascade_held[CAS_THROWBACK]) cascade_throwback_claimed=can_throwback;
    cascade_square_tick(source,pad,keys,keycount,mouse,source==0 ? !menu : playing,now<cascade_interact_until,claimed);
    const int prone_was_held=cascade_held[CAS_PRONE];
    const int breath_was_held=cascade_held[CAS_BREATH];
    float directions[8]={0};
    for (int action=0;action<CAS_COUNT;action++) {
        if ((action==PBA_SQUARE && !menu) || action==CAS_INTERACT ||
            (source && action==CAS_THROWBACK) ||
            (source==0 && (action==PBA_L2 || action==PBA_R2))) continue;
        CascadeInput in=action==CAS_THROWBACK ? throwback : cascade_inputs[source][action];
        if (source==1 && action<PBA_N && in.kind==CAS_NONE && pbind.in[action]>=0)
            in=(CascadeInput){CAS_PAD,pbind.in[action],1};
        if (action>=CAS_DIR && action<CAS_SPRINT && in.kind==CAS_NONE && source==1) {
            int d=action-CAS_DIR;
            in=(CascadeInput){CAS_AXIS,d/2,d%2?1:-1};
        }
        float value=cascade_sample(in,pad,keys,keycount,mouse);
        if (source && cascade_input_claimed(in,claimed))
            value=0;
        if (source && (action==PBA_L3 || action==PBA_R3 ||
            ((action==PBA_L2 || action==PBA_R2) && !display_pstv_active()) ||
            (codbod_streak_aiming && (action==PBA_L || action==PBA_R)))) value=0;
        if (action>=CAS_DIR && action<CAS_SPRINT) { directions[action-CAS_DIR]=value; continue; }
        int down=value>(cascade_held[action]?.3f:.55f);
        if (down==cascade_held[action]) continue;
        cascade_held[action]=down;
        if (action>=CAS_TOUCH && action<CAS_DIR) {
            const int slot=action-CAS_TOUCH;
            if (!down) cascade_press_touch(slot,0,0,0);
            else if (action==CAS_THROWBACK) {
                if (cascade_throwback_claimed && can_throwback) cascade_press_touch(slot,1,throwback_x,throwback_y);
            } else if (source && action==CAS_KNIFE && (buttons&LTRIG) &&
                       (signals&CODQ_STEADY || now<cascade_scope_until) &&
                       cascade_same_input(in,cascade_inputs[source][CAS_BREATH])) {
                /* Consume this press until release, even if the scope exits first. */
                continue;
            } else if (playing && (action==CAS_STREAK ?
                       codbod_touch_recent(&codbod_streak_seen) && !codbod_touch_interaction_active() :
                       (signals&cascade_signal[slot]) != 0) &&
                       !(!source && can_throwback && cascade_same_input(in,throwback))) {
                const CodBodHudWidget *widget=&codbod_hud_widgets[cascade_widget[slot]];
                /* Moving an element does not move the guest's touch target. */
                cascade_press_touch(slot,1,widget->left+widget->right,widget->top+widget->bottom);
            }
        }
        else if (action<PBA_N) cascade_dispatch_button(pad,action,down);
    }
    const uint64_t sample=__atomic_load_n(&cascade_posture_sample,__ATOMIC_ACQUIRE);
    const int allow=!source && !menu && !codbod_movie_owner() && !(buttons&CIRCLE) &&
                    !codbod_streak_aiming && !overlay_game_paused();
    const int press=cascade_held[CAS_PRONE] && !prone_was_held;
    const int circle=codbod_prone_tick(&cascade_prone,now,sample,allow,press);
    if (circle || !allow || cascade_held[PBA_CIRCLE])
        __atomic_store_n(&cascade_prone_hint,circle?now+1100000:0,__ATOMIC_RELAXED);
    __atomic_store_n(&cascade_prone_button,circle?CIRCLE:0,__ATOMIC_RELAXED);
    const int aiming=!menu && (buttons&LTRIG);
    if (!aiming) cascade_scope_until=0;
    // An isolated present without the scope draw must not lift a held rear contact.
    else if (signals&CODQ_STEADY) cascade_scope_until=now+100000;
    const int scoped=now<cascade_scope_until;
    const int breath=scoped && cascade_held[CAS_BREATH];
    if (!scoped) cascade_breath_latched=0;
    else if (source && breath && !breath_was_held) cascade_breath_latched=!cascade_breath_latched;
    const int rear=source==0 ? cascade_hold_ready(breath,now,&cascade_breath_start) : cascade_breath_latched;
    if (rear!=cascade_rear_active) {
        cascade_press_touch(CASCADE_REAR_CONTACT,rear,960,544);
        cascade_rear_active=rear;
    }
    if (source==0) {
        for (int d=0;d<4;d++) cascade_kb_move[d]=directions[d]>.5f;
        cascade_kb_sprint=!menu && !aiming && cascade_held[CAS_SPRINT];
    } else if (cascade_axis[source] || source==2) {
        for (int a=0;a<4;a++) pad_raw[a]=(int16_t)lroundf(fmaxf(-32768,fminf(32767,(directions[2*a+1]-directions[2*a])*32768.f)));
        pad_sticks(-1); cascade_stick_active=1;
    }
    if (source && codbod_streak_aiming) sticks[2]=sticks[3]=128;
}
