#include "keyboard/keyboard.h"

#include <stdint.h>

#include "board_config.h"
#include "keyboard/key_event.h"
#include "keyboard/matrix.h"
#include "pico/stdlib.h"

static uint64_t last_scan_us;

void keyboard_init(void)
{
    matrix_init();
    key_event_init();
    last_scan_us = 0;
}

bool keyboard_task(void)
{
    const uint64_t now_us = time_us_64();
    if ((now_us - last_scan_us) < MATRIX_SCAN_INTERVAL_US)
    {
        return false;
    }

    last_scan_us = now_us;

    if (!matrix_debounce_update())
    {
        return false;
    }

    key_event_update_from_matrix();
    return true;
}
