#ifndef NATIV_CODBOD_DISPLAY_OPTIONS_H
#define NATIV_CODBOD_DISPLAY_OPTIONS_H

#include <math.h>
#include <ctype.h>
#include <stdlib.h>

typedef struct {
    const char *key;
    const char *label;
    const char *help;
    const char *format;
    float neutral, low, high;
} CodBodDisplayOption;

enum { CODBOD_BRIGHTNESS, CODBOD_CONTRAST, CODBOD_GAMMA, CODBOD_SATURATION, CODBOD_TEMPERATURE, CODBOD_TINT, CODBOD_SHADOWS, CODBOD_HIGHLIGHTS, CODBOD_DISPLAY_OPTIONS };

static const CodBodDisplayOption codbod_display_options[CODBOD_DISPLAY_OPTIONS] = {
    {"codbod_display_brightness", "Brightness", "Changes the brightness of the finished image.", "%+.0f%%", 0, -50, 50},
    {"codbod_display_contrast", "Contrast", "Changes separation between light and dark tones.", "%+.0f%%", 0, -35, 35},
    {"codbod_display_gamma", "Gamma", "Adjusts midtones. 1.00 is original.", "%.2f", 1, 0.65f, 1.60f},
    {"codbod_display_saturation", "Saturation", "Changes colour intensity.", "%.0f%%", 100, 0, 160},
    {"codbod_display_temperature", "Temperature", "Balances warm and cool tones.", "%+.0f", 0, -50, 50},
    {"codbod_display_tint", "Tint", "Balances green and magenta.", "%+.0f", 0, -50, 50},
    {"codbod_display_shadows", "Shadows", "Adjusts dark areas.", "%+.0f", 0, -50, 50},
    {"codbod_display_highlights", "Highlights", "Adjusts light areas.", "%+.0f", 0, -50, 50},
};

static inline float codbod_display_value(int option, double value) {
    const CodBodDisplayOption *def = &codbod_display_options[option];
    return isfinite(value) ? fminf(def->high, fmaxf(def->low, (float)value)) : def->neutral;
}

static inline float codbod_display_parse(int option, const char *text) {
    char *end;
    const double value = strtod(text, &end);
    if (end == text) return codbod_display_options[option].neutral;
    while (isspace((unsigned char)*end)) end++;
    return *end ? codbod_display_options[option].neutral : codbod_display_value(option, value);
}

#define CODBOD_KILL_MARKER_KEY "codbod_kill_marker"
#define CODBOD_MOUSE_FIRE_KEY "codbod_mouse_fire_button"
#define CODBOD_MOUSE_AIM_KEY "codbod_mouse_aim_button"

#endif
