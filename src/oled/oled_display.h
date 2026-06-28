#ifndef OLED_DISPLAY_H
#define OLED_DISPLAY_H

// High-level OLED display coordinator: initializes the SSD1306 driver, selects
// assets from app state, and advances animations.

void oled_display_init(void);
void oled_display_task(void);

#endif
