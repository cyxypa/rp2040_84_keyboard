#ifndef MATRIX_H
#define MATRIX_H

#include <stdbool.h>
#include <stdint.h>

#include "board_config.h"

// Low-level matrix scanning and debounce. This module knows only physical row
// and column state; HID and OLED behavior are handled by higher layers.

void matrix_init(void);
bool matrix_debounce_update(void);
bool matrix_is_pressed(uint8_t row, uint8_t col);

#endif
