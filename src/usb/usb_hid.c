#include "usb/usb_hid.h"

#include <string.h>

#include "board_config.h"
#include "keyboard/keymap.h"
#include "keyboard/matrix.h"
#include "tusb.h"

static bool report_dirty = true;
static volatile uint8_t host_keyboard_leds;
static volatile bool host_caps_lock;

void usb_hid_init(void)
{
    tusb_init();
}

void usb_hid_mark_report_dirty(void)
{
    report_dirty = true;
}

static bool build_keyboard_report(uint8_t *modifier, uint8_t keycodes[HID_MAX_KEYS])
{
    memset(keycodes, 0, HID_MAX_KEYS);
    *modifier = 0;

    uint8_t key_index = 0;
    bool any_pressed = false;

    for (uint8_t r = 0; r < MATRIX_ROWS; r++)
    {
        for (uint8_t c = 0; c < MATRIX_COLS; c++)
        {
            if (!matrix_is_pressed(r, c))
            {
                continue;
            }

            any_pressed = true;

            const key_id_t key = keymap_get_key(r, c);
            const key_action_t action = keymap_get_action(key);

            switch (action.type)
            {
                case KEY_ACTION_MODIFIER:
                    *modifier |= action.modifier;
                    break;

                case KEY_ACTION_HID:
                    if (action.keycode != 0 && key_index < HID_MAX_KEYS)
                    {
                        keycodes[key_index++] = action.keycode;
                    }
                    break;

                case KEY_ACTION_FN:
                case KEY_ACTION_NONE:
                default:
                    break;
            }
        }
    }

    return any_pressed;
}

static void send_keyboard_report(void)
{
    uint8_t modifier = 0;
    uint8_t keycodes[HID_MAX_KEYS] = { 0 };
    const bool any_pressed = build_keyboard_report(&modifier, keycodes);

    if (any_pressed && tud_suspended())
    {
        tud_remote_wakeup();
    }

    if (tud_hid_ready())
    {
        tud_hid_keyboard_report(0, modifier, keycodes);
        report_dirty = false;
    }
}

void usb_hid_task(void)
{
    if (report_dirty)
    {
        send_keyboard_report();
    }
}

void usb_hid_set_host_keyboard_leds(uint8_t leds)
{
    host_keyboard_leds = leds;
    host_caps_lock = (leds & 0x02u) != 0u;
}

uint8_t usb_hid_host_keyboard_leds(void)
{
    return host_keyboard_leds;
}

bool usb_hid_host_caps_lock(void)
{
    return host_caps_lock;
}
