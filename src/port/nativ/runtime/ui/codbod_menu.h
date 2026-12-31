#ifndef NATIV_CODBOD_MENU_H
#define NATIV_CODBOD_MENU_H

#include <SDL3/SDL.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif
void codbod_menu_init(void);
int codbod_menu_active(void);
int codbod_menu_owns_cursor(void);
int codbod_menu_start_prompt(float *x, float *y);
void codbod_menu_click(float x, float y, int back);
void codbod_menu_wheel(float x, float y, float amount);
void codbod_menu_cancel_request(void);
int codbod_menu_has_prompt(int action);
void codbod_menu_tick(int enabled);
uint32_t codbod_menu_buttons(void);
SDL_Cursor *codbod_menu_make_cursor(void);
void window_codbod_touch_interaction_hint(void);
void window_codbod_streak_button_hint(void);
#ifdef __cplusplus
}
#endif

#endif
