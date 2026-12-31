#ifndef CODBOD_INLINE_ICON_H
#define CODBOD_INLINE_ICON_H
#include "padbind.h"
#include "cascade_bindings.h"
#include "prompt_icon.h"

enum { TEXT_TOUCH=CAS_COUNT, TEXT_MOUSE, TEXT_ACTIONS };
extern int window_kbm_active(void);
extern PromptIcon window_codbod_target_trigger(void);
extern PromptIcon window_codbod_movement_icon(int direction);

static inline PromptIcon codbod_inline_icon(int action) {
    PromptIcon icon;
    if (action==TEXT_MOUSE) return (PromptIcon){.style=PROMPT_MOUSE_MOVE};
    if (action==TEXT_TOUCH) {
        if (window_kbm_active()) return (PromptIcon){.style=PROMPT_MOUSE_LEFT};
        return window_codbod_target_trigger();
    }
    if (action>=CAS_DIR && action<CAS_DIR+4) icon=window_codbod_movement_icon(action-CAS_DIR);
    else icon=window_codbod_bound_icon(action);
    if (!icon.style && action==CAS_SPRINT) icon=window_codbod_bound_icon(PBA_DOWN);
    if (!icon.style && action==CAS_STREAK) icon=window_codbod_bound_icon(PBA_RIGHT);
    if (!icon.style && action==CAS_THROWBACK) icon=window_codbod_bound_icon(CAS_LETHAL);
    return icon.style?icon:(PromptIcon){PROMPT_KEY,"-"};
}

static inline int codbod_inline_wide(PromptIcon icon) {
    return icon.style==PROMPT_KEY && icon.label[0] && icon.label[1] && icon.label[2];
}
#endif
