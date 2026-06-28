#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

#include "hardware/i2c.h"

// Central hardware configuration for the RP2040 84-key firmware.
// GPIO values and matrix dimensions are kept here so module code does not
// duplicate board-specific wiring assumptions.

#define MATRIX_ROWS 6u
#define MATRIX_COLS 17u
#define HID_MAX_KEYS 6u

// Scan method: columns are driven active-high one at a time; rows use pulldown.
#define MATRIX_COL_PINS { 3u, 4u, 5u, 6u, 7u, 8u, 10u, 11u, 12u, 13u, 14u, 21u, 22u, 23u, 24u, 25u, 2u }
#define MATRIX_ROW_PINS { 26u, 20u, 17u, 16u, 15u, 9u }

#define MATRIX_DEBOUNCE_TICKS 5u
#define MATRIX_SCAN_INTERVAL_US 1000u
#define MATRIX_COL_SETTLE_US 30u

// RT72-RGBCSH-I8W1 6028 LEDs through the 74AHCT1G125 buffer.
#define RGB_LED_DATA_PIN 27u
#define RGB_LED_COUNT 84u
#define RGB_LED_BOOT_BRIGHTNESS 32u

// OLED1 is a 0.91 inch SSD1306 I2C module on I2C1.
#define OLED_I2C_PORT i2c1
#define OLED_I2C_BAUDRATE 400000u
#define OLED_SDA_PIN 18u
#define OLED_SCL_PIN 19u
#define OLED_WIDTH 128u
#define OLED_HEIGHT 32u
#define OLED_ADDR_PRIMARY 0x3Cu
#define OLED_ADDR_SECONDARY 0x3Du

// The physical 128x32 panel is mounted vertically. Drawing is performed on a
// logical 32x128 canvas and then rotated clockwise when flushed to SSD1306 RAM.
#define OLED_LOGICAL_WIDTH OLED_HEIGHT
#define OLED_LOGICAL_HEIGHT OLED_WIDTH
#define OLED_FRAME_BYTES ((OLED_LOGICAL_WIDTH * OLED_LOGICAL_HEIGHT) / 8u)

// HID reports are sent immediately after debounced matrix changes; the value is
// kept as configuration documentation for the scan/report cadence.
#define HID_REPORT_INTERVAL_US MATRIX_SCAN_INTERVAL_US

// GIF frame delays come from oled_assets.c. This task poll interval documents
// that OLED animation timing is checked every main-loop iteration.
#define OLED_ANIMATION_TASK_INTERVAL_US 0u

#endif
