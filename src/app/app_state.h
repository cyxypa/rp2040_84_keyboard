#ifndef APP_STATE_H
#define APP_STATE_H

#include <stdbool.h>

// Firmware-level state shared by keyboard, USB, and OLED display modules.

typedef enum
{
    OLED_MODE_START = 0,
    OLED_MODE_START_HOLD,
    OLED_MODE_CAPS_LOCK,
    OLED_MODE_FN_LOCK,
    OLED_MODE_TELL_ME
} oled_mode_t;

void app_state_init(void);
void app_state_task(void);

bool app_state_fn_lock_enabled(void);
bool app_state_tell_me_enabled(void);
bool app_state_caps_lock_enabled(void);

void app_state_set_start_animation_finished(bool finished);
bool app_state_start_animation_finished(void);
oled_mode_t app_state_get_oled_mode(void);

#endif
