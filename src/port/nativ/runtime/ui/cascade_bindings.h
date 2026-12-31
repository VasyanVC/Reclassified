#ifndef RECLASSIFIED_CASCADE_BINDINGS_H
#define RECLASSIFIED_CASCADE_BINDINGS_H

/* Stable names shared by the Windows launcher and the game's SDL input reader. */
static const char *const cascade_actions[] = {
    "cross","circle","square","triangle","l","r","start","select","up","down","left","right","l2","r2","l3","r3",
    "tactical","lethal","knife","streak","throwback","lxneg","lxpos","lyneg","lypos","rxneg","rxpos","ryneg","rypos",
    "sprint","interact","breath","prone"
};
enum { CAS_TOUCH=16, CAS_TACTICAL=CAS_TOUCH, CAS_LETHAL, CAS_KNIFE, CAS_STREAK, CAS_THROWBACK,
       CAS_DIR, CAS_SPRINT=29, CAS_INTERACT, CAS_BREATH, CAS_PRONE, CAS_COUNT };
static const char *const cascade_prefix[] = {"bind_cascade_","padbind_cascade_","padbind_cascade_custom_"};
static inline void cascade_key(char *out, size_t size, int source, int action) {
    snprintf(out, size, "%s%s", cascade_prefix[source], cascade_actions[action]);
}

static const char *const cascade_overlay_keys[] = {"bind_cascade_overlay","padbind_cascade_overlay","padbind_cascade_custom_overlay"};
static const char *const cascade_overlay_defaults[] = {"F10","guide","guide"};

#ifdef __cplusplus
static const struct { const char *name; double low,high; } cascade_device_values[] = {
    {"bind_cascade_touch_speed",.25,3}, {"padbind_cascade_touch_speed",.25,3},
    {"padbind_cascade_custom_touch_speed",.25,3}, {"padbind_cascade_deadzone",0,.5},
    {"padbind_cascade_custom_deadzone",0,.5}
};
template <class Visitor> static void cascade_each_key(Visitor visit) {
    for (const auto &option : cascade_device_values) visit(option.name,"inherit");
    for (int i=0; i<3; ++i) visit(cascade_overlay_keys[i],cascade_overlay_defaults[i]);
    visit("padbind_cascade_device","standard");
    visit("padbind_cascade_layout","auto");
    visit("padbind_cascade_custom_layout","playstation");
    for (int source=0; source<3; ++source) for (int action=0; action<CAS_COUNT; ++action) {
        if (source && action==CAS_PRONE) continue;
        char name[64]; cascade_key(name,sizeof name,source,action);
        visit(name,"none");
    }
}
static inline bool cascade_is_key(const char *key) {
    return !strncmp(key,"bind_cascade_",13) || !strncmp(key,"padbind_cascade_",16);
}
static inline bool cascade_accepts(const char *key,const char *value) {
    if (!strcmp(key,cascade_overlay_keys[0])) return SDL_GetKeyFromName(value)!=SDLK_UNKNOWN;
    if (!strcmp(key,cascade_overlay_keys[1]) || !strcmp(key,cascade_overlay_keys[2])) {
        if (!strcmp(value,"guide") || pb_input_parse(value)>=0) return true;
        if (!strncmp(value,"button",6) && !strcmp(key,cascade_overlay_keys[2])) {
            char *end=nullptr;
            long index=strtol(value+6,&end,10);
            return value[6]>='0' && value[6]<='9' && !*end && index>=0 && index<128;
        }
        return SDL_GetGamepadButtonFromString(value)!=SDL_GAMEPAD_BUTTON_INVALID;
    }
    for (const auto &option : cascade_device_values) if (!strcmp(key,option.name)) {
        if (!strcmp(value,"inherit")) return true;
        char *end=nullptr;
        double n=strtod(value,&end);
        return end!=value && !*end && n>=option.low && n<=option.high;
    }
    if (!strcmp(key,"padbind_cascade_device")) return !strcmp(value,"custom") || !strcmp(value,"standard");
    const bool standard_layout = !strcmp(key,"padbind_cascade_layout");
    if (standard_layout || !strcmp(key,"padbind_cascade_custom_layout"))
        return (standard_layout && !strcmp(value,"auto")) || !strcmp(value,"xbox") ||
            !strcmp(value,"playstation") || !strcmp(value,"nintendo");
    for (int source=0; source<3; ++source) for (int action=0; action<CAS_COUNT; ++action) {
        if (source && action==CAS_PRONE) continue;
        char name[64]; cascade_key(name,sizeof name,source,action);
        if (strcmp(key,name)) continue;
        if (!strcmp(value,"none") || (!strcmp(value,"disabled") &&
            (action>=CAS_INTERACT || (source==1 && action>=CAS_DIR && action<CAS_SPRINT)))) return true;
        if (!source && !strcmp(value,"wheel")) return !strcmp(key,"bind_cascade_triangle");
        if (!source) return (!strncmp(value,"mouse",5) && strlen(value)==6 && value[5]>='1' && value[5]<='5')
            || SDL_GetKeyFromName(value)!=SDLK_UNKNOWN;
        if (pb_input_parse(value)>=0) return true;
        const bool raw_button=!strncmp(value,"button",6);
        const bool raw_axis=!strncmp(value,"rawaxis",7);
        if ((!raw_button && !raw_axis && strncmp(value,"axis",4)) || (source!=2 && (raw_button||raw_axis))) return false;
        const char *digits=value+(raw_button?6:raw_axis?7:4);
        char *end=nullptr;
        long index=strtol(digits,&end,10);
        return *digits>='0' && *digits<='9' && index>=0 && index<=(raw_button?127:raw_axis?31:3)
            && (raw_button?!*end:((*end=='+' || *end=='-') && !end[1]));
    }
    return false;
}
#endif
#endif
