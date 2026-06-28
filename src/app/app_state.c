#include "app/app_state.h"

#include "keyboard/key_event.h"
#include "keyboard/keymap.h"
#include "usb/usb_hid.h"

static bool fn_lock_enabled;
static bool tell_me_enabled;
static bool start_animation_finished;

void app_state_init(void)
{
    fn_lock_enabled = false;
    tell_me_enabled = false;
    start_animation_finished = false;
}

void app_state_task(void)
{
    // Fn Lock and tell_me are toggled only on press edges, matching the old
    // previous-state logic and preventing repeated toggles while held.
    if (key_event_pressed_edge(KEY_FUNC5))
    {
        tell_me_enabled = !tell_me_enabled;
    }

    if (key_event_pressed_edge(KEY_FN))
    {
        fn_lock_enabled = !fn_lock_enabled;
    }

    key_event_clear_edges();
}

bool app_state_fn_lock_enabled(void)
{
    return fn_lock_enabled;
}

bool app_state_tell_me_enabled(void)
{
    return tell_me_enabled;
}

bool app_state_caps_lock_enabled(void)
{
    return usb_hid_host_caps_lock();
}

void app_state_set_start_animation_finished(bool finished)
{
    start_animation_finished = finished;
}

bool app_state_start_animation_finished(void)
{
    return start_animation_finished;
}

oled_mode_t app_state_get_oled_mode(void)
{
    if (!start_animation_finished)
    {
        return OLED_MODE_START;
    }

    // Display priority after boot: tell_me > Caps Lock > Fn Lock > start hold.
    if (tell_me_enabled)
    {
        return OLED_MODE_TELL_ME;
    }

    if (app_state_caps_lock_enabled())
    {
        return OLED_MODE_CAPS_LOCK;
    }

    if (fn_lock_enabled)
    {
        return OLED_MODE_FN_LOCK;
    }

    return OLED_MODE_START_HOLD;
}
