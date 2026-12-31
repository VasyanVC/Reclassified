#ifndef NATIV_PROMPT_ICON_H
#define NATIV_PROMPT_ICON_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PROMPT_ORIGINAL,
    PROMPT_KEY,
    PROMPT_FACE,
    PROMPT_SHOULDER,
    PROMPT_MOUSE_LEFT,
    PROMPT_MOUSE_RIGHT,
    PROMPT_ARROW_UP,
    PROMPT_ARROW_DOWN,
    PROMPT_ARROW_LEFT,
    PROMPT_ARROW_RIGHT,
    PROMPT_PS_CROSS,
    PROMPT_PS_CIRCLE,
    PROMPT_PS_SQUARE,
    PROMPT_PS_TRIANGLE,
    PROMPT_MOUSE_MIDDLE,
    PROMPT_MOUSE_X1,
    PROMPT_MOUSE_X2,
    PROMPT_MOUSE_WHEEL_UP,
    PROMPT_MOUSE_WHEEL_DOWN,
    PROMPT_MOUSE_WHEEL_LEFT,
    PROMPT_MOUSE_WHEEL_RIGHT,
    PROMPT_MOUSE_MOVE,
    PROMPT_STICK,
    PROMPT_DPAD,
    PROMPT_PAD_MENU,
    PROMPT_PAD_VIEW,
    PROMPT_PAD_CAPTURE,
    PROMPT_PAD_TOUCH,
    PROMPT_PAD_HOME,
    PROMPT_PAD_SHARE,
    PROMPT_PAD_MIC,
    PROMPT_MOUSE_WHEEL_BOTH,
    PROMPT_STYLE_COUNT,
};

typedef struct { uint8_t style; char label[8]; } PromptIcon;

PromptIcon window_codbod_prompt_icon(int action, int mouse_look);
PromptIcon window_codbod_bound_icon(int action);

/* Draw a centered solid cap into tightly packed straight RGBA8. Alpha encodes
 * both the transparent margin and the symbol cutout. An original, empty,
 * unsupported or out-of-range request leaves rgba untouched. */
void prompt_icon_configure(int size, int opacity);
void prompt_icon_draw(PromptIcon icon, uint8_t *rgba, unsigned w, unsigned h);

/* Draw ink inside the cap for a standalone RGBA HUD prompt. */
void prompt_icon_draw_hud(PromptIcon icon, uint8_t *rgba, unsigned w, unsigned h);

#ifdef __cplusplus
}
#endif

#endif
