#include "oled/oled_display.h"

#include <stdbool.h>
#include <stdint.h>

#include "app/app_state.h"
#include "oled/oled.h"
#include "oled/oled_anim.h"
#include "oled/oled_assets.h"
#include "pico/stdlib.h"

typedef enum
{
    OLED_DISPLAY_INVALID = 0,
    OLED_DISPLAY_START,
    OLED_DISPLAY_START_HOLD,
    OLED_DISPLAY_CAPS_LOCK,
    OLED_DISPLAY_FN_LOCK,
    OLED_DISPLAY_TELL_ME
} oled_display_view_t;

static const oled_animation_t OLED_ANIM_START = {
    oled_start_frames,
    oled_start_frame_ms,
    OLED_START_FRAME_COUNT,
    false
};

static const oled_animation_t OLED_ANIM_FN_LOCK = {
    oled_fn_lock_frames,
    oled_fn_lock_frame_ms,
    OLED_FN_LOCK_FRAME_COUNT,
    true
};

static const oled_animation_t OLED_ANIM_TELL_ME = {
    oled_tell_me_frames,
    oled_tell_me_frame_ms,
    OLED_TELL_ME_FRAME_COUNT,
    true
};

static oled_display_view_t current_view = OLED_DISPLAY_INVALID;
static oled_anim_player_t anim_player;

static oled_display_view_t display_view_from_mode(oled_mode_t mode)
{
    switch (mode)
    {
        case OLED_MODE_START:
            return OLED_DISPLAY_START;

        case OLED_MODE_START_HOLD:
            return OLED_DISPLAY_START_HOLD;

        case OLED_MODE_CAPS_LOCK:
            return OLED_DISPLAY_CAPS_LOCK;

        case OLED_MODE_FN_LOCK:
            return OLED_DISPLAY_FN_LOCK;

        case OLED_MODE_TELL_ME:
            return OLED_DISPLAY_TELL_ME;

        default:
            return OLED_DISPLAY_START_HOLD;
    }
}

static const oled_animation_t *animation_for_view(oled_display_view_t view)
{
    switch (view)
    {
        case OLED_DISPLAY_START:
            return &OLED_ANIM_START;

        case OLED_DISPLAY_FN_LOCK:
            return &OLED_ANIM_FN_LOCK;

        case OLED_DISPLAY_TELL_ME:
            return &OLED_ANIM_TELL_ME;

        case OLED_DISPLAY_INVALID:
        case OLED_DISPLAY_START_HOLD:
        case OLED_DISPLAY_CAPS_LOCK:
        default:
            return NULL;
    }
}

static void oled_display_enter_view(oled_display_view_t view, uint64_t now_us)
{
    current_view = view;
    oled_anim_player_init(&anim_player);

    const oled_animation_t *animation = animation_for_view(view);
    if (animation != NULL)
    {
        const uint8_t *frame = oled_anim_player_start(&anim_player, animation, now_us);
        if (frame != NULL)
        {
            oled_show_frame(frame);
        }
        return;
    }

    switch (view)
    {
        case OLED_DISPLAY_CAPS_LOCK:
            oled_show_frame(oled_caps_lock_frame);
            break;

        case OLED_DISPLAY_START_HOLD:
            oled_show_frame(oled_start_frames[OLED_START_FRAME_COUNT - 1u]);
            break;

        case OLED_DISPLAY_INVALID:
        case OLED_DISPLAY_START:
        case OLED_DISPLAY_FN_LOCK:
        case OLED_DISPLAY_TELL_ME:
        default:
            break;
    }
}

static void oled_display_step_animation(uint64_t now_us)
{
    const uint8_t *frame = oled_anim_player_update(&anim_player, now_us);
    if (frame != NULL)
    {
        oled_show_frame(frame);
        return;
    }

    if (current_view == OLED_DISPLAY_START && oled_anim_player_finished(&anim_player))
    {
        app_state_set_start_animation_finished(true);
        oled_display_enter_view(OLED_DISPLAY_START_HOLD, now_us);
    }
}

void oled_display_init(void)
{
    current_view = OLED_DISPLAY_INVALID;
    oled_anim_player_init(&anim_player);
    oled_init();
}

void oled_display_task(void)
{
    if (!oled_is_ready())
    {
        return;
    }

    const uint64_t now_us = time_us_64();
    const oled_display_view_t desired = display_view_from_mode(app_state_get_oled_mode());

    if (desired != current_view)
    {
        oled_display_enter_view(desired, now_us);
    }

    oled_display_step_animation(now_us);
}
