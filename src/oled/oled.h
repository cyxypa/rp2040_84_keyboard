#ifndef OLED_H
#define OLED_H

#include <stdbool.h>
#include <stdint.h>

#include "board_config.h"

bool oled_init(void);
bool oled_is_ready(void);
void oled_clear(void);
void oled_draw_text(uint8_t x, uint8_t page, const char *text);
void oled_render(void);
void oled_show_frame(const uint8_t frame[OLED_FRAME_BYTES]);
void oled_show_status(bool usb_mounted, bool fn_down, uint8_t pressed_count, const char *last_key);

#endif
