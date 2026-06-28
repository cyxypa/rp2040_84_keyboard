#include "oled.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "hardware/gpio.h"
#include "hardware/i2c.h"
#include "pico/stdlib.h"

// Physical SSD1306 panel: 128x32 pixels, page-addressed by the controller.
#define OLED_PHYSICAL_PAGE_COUNT (OLED_HEIGHT / 8u)

// User requested a clockwise 90-degree OLED rotation for vertical mounting.
// The firmware therefore draws to a logical 32x128 canvas and rotates it
// clockwise while flushing to the physical 128x32 SSD1306 GRAM.
#define OLED_LOGICAL_PAGE_COUNT (OLED_LOGICAL_HEIGHT / 8u)

static uint8_t oled_logical_buffer[OLED_LOGICAL_WIDTH * OLED_LOGICAL_PAGE_COUNT];
static uint8_t oled_physical_buffer[OLED_WIDTH * OLED_PHYSICAL_PAGE_COUNT];
static uint8_t oled_addr = OLED_ADDR_PRIMARY;
static bool oled_ready = false;

// 5x7 ASCII font, columns are stored LSB-at-top.
// Covers ASCII 0x20..0x7F. Lowercase is converted to uppercase before lookup.
static const uint8_t font5x7[96][5] = {
    {0x00,0x00,0x00,0x00,0x00}, // 0x20 ' '
    {0x00,0x00,0x5F,0x00,0x00}, // !
    {0x00,0x07,0x00,0x07,0x00}, // "
    {0x14,0x7F,0x14,0x7F,0x14}, // #
    {0x24,0x2A,0x7F,0x2A,0x12}, // $
    {0x23,0x13,0x08,0x64,0x62}, // %
    {0x36,0x49,0x55,0x22,0x50}, // &
    {0x00,0x05,0x03,0x00,0x00}, // '
    {0x00,0x1C,0x22,0x41,0x00}, // (
    {0x00,0x41,0x22,0x1C,0x00}, // )
    {0x14,0x08,0x3E,0x08,0x14}, // *
    {0x08,0x08,0x3E,0x08,0x08}, // +
    {0x00,0x50,0x30,0x00,0x00}, // ,
    {0x08,0x08,0x08,0x08,0x08}, // -
    {0x00,0x60,0x60,0x00,0x00}, // .
    {0x20,0x10,0x08,0x04,0x02}, // /
    {0x3E,0x51,0x49,0x45,0x3E}, // 0
    {0x00,0x42,0x7F,0x40,0x00}, // 1
    {0x42,0x61,0x51,0x49,0x46}, // 2
    {0x21,0x41,0x45,0x4B,0x31}, // 3
    {0x18,0x14,0x12,0x7F,0x10}, // 4
    {0x27,0x45,0x45,0x45,0x39}, // 5
    {0x3C,0x4A,0x49,0x49,0x30}, // 6
    {0x01,0x71,0x09,0x05,0x03}, // 7
    {0x36,0x49,0x49,0x49,0x36}, // 8
    {0x06,0x49,0x49,0x29,0x1E}, // 9
    {0x00,0x36,0x36,0x00,0x00}, // :
    {0x00,0x56,0x36,0x00,0x00}, // ;
    {0x08,0x14,0x22,0x41,0x00}, // <
    {0x14,0x14,0x14,0x14,0x14}, // =
    {0x00,0x41,0x22,0x14,0x08}, // >
    {0x02,0x01,0x51,0x09,0x06}, // ?
    {0x32,0x49,0x79,0x41,0x3E}, // @
    {0x7E,0x11,0x11,0x11,0x7E}, // A
    {0x7F,0x49,0x49,0x49,0x36}, // B
    {0x3E,0x41,0x41,0x41,0x22}, // C
    {0x7F,0x41,0x41,0x22,0x1C}, // D
    {0x7F,0x49,0x49,0x49,0x41}, // E
    {0x7F,0x09,0x09,0x09,0x01}, // F
    {0x3E,0x41,0x49,0x49,0x7A}, // G
    {0x7F,0x08,0x08,0x08,0x7F}, // H
    {0x00,0x41,0x7F,0x41,0x00}, // I
    {0x20,0x40,0x41,0x3F,0x01}, // J
    {0x7F,0x08,0x14,0x22,0x41}, // K
    {0x7F,0x40,0x40,0x40,0x40}, // L
    {0x7F,0x02,0x0C,0x02,0x7F}, // M
    {0x7F,0x04,0x08,0x10,0x7F}, // N
    {0x3E,0x41,0x41,0x41,0x3E}, // O
    {0x7F,0x09,0x09,0x09,0x06}, // P
    {0x3E,0x41,0x51,0x21,0x5E}, // Q
    {0x7F,0x09,0x19,0x29,0x46}, // R
    {0x46,0x49,0x49,0x49,0x31}, // S
    {0x01,0x01,0x7F,0x01,0x01}, // T
    {0x3F,0x40,0x40,0x40,0x3F}, // U
    {0x1F,0x20,0x40,0x20,0x1F}, // V
    {0x3F,0x40,0x38,0x40,0x3F}, // W
    {0x63,0x14,0x08,0x14,0x63}, // X
    {0x07,0x08,0x70,0x08,0x07}, // Y
    {0x61,0x51,0x49,0x45,0x43}, // Z
    {0x00,0x7F,0x41,0x41,0x00}, // [
    {0x02,0x04,0x08,0x10,0x20}, // backslash
    {0x00,0x41,0x41,0x7F,0x00}, // ]
    {0x04,0x02,0x01,0x02,0x04}, // ^
    {0x40,0x40,0x40,0x40,0x40}, // _
    {0x00,0x01,0x02,0x04,0x00}, // `
    {0x20,0x54,0x54,0x54,0x78}, // a
    {0x7F,0x48,0x44,0x44,0x38}, // b
    {0x38,0x44,0x44,0x44,0x20}, // c
    {0x38,0x44,0x44,0x48,0x7F}, // d
    {0x38,0x54,0x54,0x54,0x18}, // e
    {0x08,0x7E,0x09,0x01,0x02}, // f
    {0x0C,0x52,0x52,0x52,0x3E}, // g
    {0x7F,0x08,0x04,0x04,0x78}, // h
    {0x00,0x44,0x7D,0x40,0x00}, // i
    {0x20,0x40,0x44,0x3D,0x00}, // j
    {0x7F,0x10,0x28,0x44,0x00}, // k
    {0x00,0x41,0x7F,0x40,0x00}, // l
    {0x7C,0x04,0x18,0x04,0x78}, // m
    {0x7C,0x08,0x04,0x04,0x78}, // n
    {0x38,0x44,0x44,0x44,0x38}, // o
    {0x7C,0x14,0x14,0x14,0x08}, // p
    {0x08,0x14,0x14,0x18,0x7C}, // q
    {0x7C,0x08,0x04,0x04,0x08}, // r
    {0x48,0x54,0x54,0x54,0x20}, // s
    {0x04,0x3F,0x44,0x40,0x20}, // t
    {0x3C,0x40,0x40,0x20,0x7C}, // u
    {0x1C,0x20,0x40,0x20,0x1C}, // v
    {0x3C,0x40,0x30,0x40,0x3C}, // w
    {0x44,0x28,0x10,0x28,0x44}, // x
    {0x0C,0x50,0x50,0x50,0x3C}, // y
    {0x44,0x64,0x54,0x4C,0x44}, // z
    {0x00,0x08,0x36,0x41,0x00}, // {
    {0x00,0x00,0x7F,0x00,0x00}, // |
    {0x00,0x41,0x36,0x08,0x00}, // }
    {0x08,0x04,0x08,0x10,0x08}, // ~
    {0x00,0x06,0x09,0x09,0x06}  // DEL placeholder
};

static bool oled_write_command(uint8_t command)
{
    if (!oled_ready && command != 0xAEu)
    {
        return false;
    }

    uint8_t packet[2] = { 0x00u, command };
    return i2c_write_blocking(OLED_I2C_PORT, oled_addr, packet, sizeof(packet), false) == (int) sizeof(packet);
}

static bool oled_write_command_list(const uint8_t *commands, size_t count)
{
    for (size_t i = 0; i < count; i++)
    {
        uint8_t packet[2] = { 0x00u, commands[i] };
        if (i2c_write_blocking(OLED_I2C_PORT, oled_addr, packet, sizeof(packet), false) != (int) sizeof(packet))
        {
            return false;
        }
    }
    return true;
}

static bool oled_probe_address(uint8_t addr)
{
    uint8_t packet[2] = { 0x00u, 0xAEu };
    return i2c_write_blocking(OLED_I2C_PORT, addr, packet, sizeof(packet), false) == (int) sizeof(packet);
}

bool oled_init(void)
{
    oled_ready = false;
    memset(oled_logical_buffer, 0, sizeof(oled_logical_buffer));
    memset(oled_physical_buffer, 0, sizeof(oled_physical_buffer));

    i2c_init(OLED_I2C_PORT, OLED_I2C_BAUDRATE);
    gpio_set_function(OLED_SDA_PIN, GPIO_FUNC_I2C);
    gpio_set_function(OLED_SCL_PIN, GPIO_FUNC_I2C);
    gpio_pull_up(OLED_SDA_PIN);
    gpio_pull_up(OLED_SCL_PIN);

    sleep_ms(50);

    if (oled_probe_address(OLED_ADDR_PRIMARY))
    {
        oled_addr = OLED_ADDR_PRIMARY;
    }
    else if (oled_probe_address(OLED_ADDR_SECONDARY))
    {
        oled_addr = OLED_ADDR_SECONDARY;
    }
    else
    {
        oled_ready = false;
        return false;
    }

    oled_ready = true;

    static const uint8_t init_sequence[] = {
        0xAEu,         // display off
        0xD5u, 0x80u, // display clock divide
        0xA8u, 0x1Fu, // multiplex ratio: 1/32 duty
        0xD3u, 0x00u, // display offset
        0x40u,        // display start line
        0x8Du, 0x14u, // charge pump enable
        0x20u, 0x02u, // page addressing mode
        0xA1u,        // segment remap, kept as original working firmware
        0xC8u,        // COM scan direction, kept as original working firmware
        0xDAu, 0x02u, // COM pins for 128x32
        0x81u, 0x7Fu, // contrast
        0xD9u, 0xF1u, // pre-charge
        0xDBu, 0x40u, // VCOMH deselect
        0xA4u,        // output follows RAM
        0xA6u,        // normal display
        0x2Eu,        // deactivate scroll
        0xAFu         // display on
    };

    if (!oled_write_command_list(init_sequence, sizeof(init_sequence)))
    {
        oled_ready = false;
        return false;
    }

    oled_clear();
    oled_render();
    return true;
}

bool oled_is_ready(void)
{
    return oled_ready;
}

void oled_clear(void)
{
    memset(oled_logical_buffer, 0, sizeof(oled_logical_buffer));
}

static void oled_set_logical_pixel(uint8_t x, uint8_t y, bool on)
{
    if (x >= OLED_LOGICAL_WIDTH || y >= OLED_LOGICAL_HEIGHT)
    {
        return;
    }

    uint16_t index = (uint16_t) (y / 8u) * OLED_LOGICAL_WIDTH + x;
    uint8_t mask = (uint8_t) (1u << (y & 7u));

    if (on)
    {
        oled_logical_buffer[index] |= mask;
    }
    else
    {
        oled_logical_buffer[index] &= (uint8_t) ~mask;
    }
}

static bool oled_get_logical_pixel(uint8_t x, uint8_t y)
{
    if (x >= OLED_LOGICAL_WIDTH || y >= OLED_LOGICAL_HEIGHT)
    {
        return false;
    }

    uint16_t index = (uint16_t) (y / 8u) * OLED_LOGICAL_WIDTH + x;
    uint8_t mask = (uint8_t) (1u << (y & 7u));
    return (oled_logical_buffer[index] & mask) != 0u;
}

static void oled_set_physical_pixel(uint8_t x, uint8_t y, bool on)
{
    if (x >= OLED_WIDTH || y >= OLED_HEIGHT)
    {
        return;
    }

    uint16_t index = (uint16_t) (y / 8u) * OLED_WIDTH + x;
    uint8_t mask = (uint8_t) (1u << (y & 7u));

    if (on)
    {
        oled_physical_buffer[index] |= mask;
    }
    else
    {
        oled_physical_buffer[index] &= (uint8_t) ~mask;
    }
}

static void oled_draw_char(uint8_t x, uint8_t page, char ch)
{
    uint8_t y = (uint8_t) (page * 8u);

    if (page >= OLED_LOGICAL_PAGE_COUNT || x >= OLED_LOGICAL_WIDTH)
    {
        return;
    }

    if ((uint8_t) ch < 0x20u || (uint8_t) ch > 0x7Fu)
    {
        ch = '?';
    }

    const uint8_t *glyph = font5x7[(uint8_t) ch - 0x20u];

    for (uint8_t col = 0; col < 5u; col++)
    {
        for (uint8_t bit = 0; bit < 7u; bit++)
        {
            if ((glyph[col] & (1u << bit)) != 0u)
            {
                oled_set_logical_pixel((uint8_t) (x + col), (uint8_t) (y + bit), true);
            }
        }
    }
}

void oled_draw_text(uint8_t x, uint8_t page, const char *text)
{
    if (text == NULL || page >= OLED_LOGICAL_PAGE_COUNT)
    {
        return;
    }

    uint8_t cursor_x = x;
    while (*text != '\0' && cursor_x < OLED_LOGICAL_WIDTH)
    {
        oled_draw_char(cursor_x, page, *text);
        cursor_x = (uint8_t) (cursor_x + 6u);
        text++;
    }
}

static void oled_logical_to_physical_rot90cw(void)
{
    memset(oled_physical_buffer, 0, sizeof(oled_physical_buffer));

    for (uint8_t ly = 0; ly < OLED_LOGICAL_HEIGHT; ly++)
    {
        for (uint8_t lx = 0; lx < OLED_LOGICAL_WIDTH; lx++)
        {
            if (oled_get_logical_pixel(lx, ly))
            {
                // Clockwise 90-degree rotation from a logical 32x128 canvas
                // into the physical SSD1306 128x32 memory.
                uint8_t px = (uint8_t) (OLED_LOGICAL_HEIGHT - 1u - ly);
                uint8_t py = lx;
                oled_set_physical_pixel(px, py, true);
            }
        }
    }
}

static bool oled_write_data_chunk(const uint8_t *data, size_t count)
{
    uint8_t packet[65];
    packet[0] = 0x40u;

    while (count > 0u)
    {
        size_t chunk = count;
        if (chunk > 64u)
        {
            chunk = 64u;
        }

        memcpy(&packet[1], data, chunk);
        if (i2c_write_blocking(OLED_I2C_PORT, oled_addr, packet, chunk + 1u, false) != (int) (chunk + 1u))
        {
            oled_ready = false;
            return false;
        }

        data += chunk;
        count -= chunk;
    }

    return true;
}

void oled_render(void)
{
    if (!oled_ready)
    {
        return;
    }

    oled_logical_to_physical_rot90cw();

    // Use page addressing commands for predictable operation on common 0.91 inch modules.
    for (uint8_t page = 0; page < OLED_PHYSICAL_PAGE_COUNT; page++)
    {
        if (!oled_write_command((uint8_t) (0xB0u + page)) ||
            !oled_write_command(0x00u) ||
            !oled_write_command(0x10u))
        {
            oled_ready = false;
            return;
        }

        const uint8_t *page_data = &oled_physical_buffer[(uint16_t) page * OLED_WIDTH];
        if (!oled_write_data_chunk(page_data, OLED_WIDTH))
        {
            return;
        }
    }
}

void oled_show_frame(const uint8_t frame[OLED_FRAME_BYTES])
{
    if (!oled_ready || frame == NULL)
    {
        return;
    }

    memcpy(oled_logical_buffer, frame, sizeof(oled_logical_buffer));
    oled_render();
}

static void oled_draw_wrapped_5col(uint8_t start_page, const char *text, uint8_t max_pages)
{
    if (text == NULL)
    {
        return;
    }

    uint8_t page = start_page;
    uint8_t pos = 0;
    char line[6];

    while (*text != '\0' && page < OLED_LOGICAL_PAGE_COUNT && pos < max_pages)
    {
        memset(line, 0, sizeof(line));
        for (uint8_t i = 0; i < 5u && *text != '\0'; i++)
        {
            line[i] = *text++;
        }
        oled_draw_text(0, page, line);
        page++;
        pos++;
    }
}

void oled_show_status(bool usb_mounted, bool fn_down, uint8_t pressed_count, const char *last_key)
{
    if (!oled_ready)
    {
        return;
    }

    if (last_key == NULL || last_key[0] == '\0')
    {
        last_key = "NONE";
    }

    char count_line[6];
    snprintf(count_line, sizeof(count_line), "%02u", (unsigned) pressed_count);

    oled_clear();

    // Vertical 128x32 mounting, clockwise-rotated view: maximum 5 ASCII chars per row.
    oled_draw_text(0, 0, "84KEY");
    oled_draw_text(0, 1, "USB");
    oled_draw_text(0, 2, usb_mounted ? "READY" : "WAIT");
    oled_draw_text(0, 4, "KEYS");
    oled_draw_text(0, 5, count_line);
    oled_draw_text(0, 7, "FN");
    oled_draw_text(0, 8, fn_down ? "ON" : "OFF");
    oled_draw_text(0, 10, "LAST");
    oled_draw_wrapped_5col(11, last_key, 5);

    oled_render();
}
