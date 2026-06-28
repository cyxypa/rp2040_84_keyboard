#include "pico/stdlib.h"
#include "bsp/board.h"
#include "tusb.h"

#include "app/app_state.h"
#include "keyboard/keyboard.h"
#include "led/rgb_led.h"
#include "oled/oled_display.h"
#include "usb/usb_hid.h"

int main(void)
{
    board_init();

    keyboard_init();
    rgb_led_init();
    oled_display_init();
    app_state_init();

    sleep_ms(10);
    rgb_led_show_boot_colors();

    usb_hid_init();

    while (true)
    {
        tud_task();

        if (keyboard_task())
        {
            usb_hid_mark_report_dirty();
        }

        app_state_task();
        usb_hid_task();
        oled_display_task();

        tight_loop_contents();
    }

    return 0;
}
