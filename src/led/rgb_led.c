#include "led/rgb_led.h"

#include <stdint.h>

#include "board_config.h"
#include "hardware/clocks.h"
#include "hardware/pio.h"
#include "pico/stdlib.h"
#include "rt72_led.pio.h"

static PIO led_pio = pio0;
static uint led_sm = 0;

void rgb_led_init(void)
{
    uint offset = pio_add_program(led_pio, &rt72_led_program);
    pio_sm_config c = rt72_led_program_get_default_config(offset);

    sm_config_set_sideset_pins(&c, RGB_LED_DATA_PIN);
    sm_config_set_out_shift(&c, false, true, 24);
    sm_config_set_fifo_join(&c, PIO_FIFO_JOIN_TX);

    // T1=T2=T3=3 cycles, 9 cycles per LED bit. 10 MHz PIO clock gives
    // the 0.3/0.6 us timing used by the RT72 data sheet.
    const float div = (float) clock_get_hz(clk_sys) / 10000000.0f;
    sm_config_set_clkdiv(&c, div);

    pio_gpio_init(led_pio, RGB_LED_DATA_PIN);
    pio_sm_set_consecutive_pindirs(led_pio, led_sm, RGB_LED_DATA_PIN, 1, true);

    pio_sm_init(led_pio, led_sm, offset, &c);
    pio_sm_set_enabled(led_pio, led_sm, true);
}

static inline void rt72_put_pixel(uint8_t r, uint8_t g, uint8_t b)
{
    const uint32_t grb = ((uint32_t) g << 16) | ((uint32_t) r << 8) | (uint32_t) b;
    pio_sm_put_blocking(led_pio, led_sm, grb << 8u);
}

static uint8_t scale8(uint8_t value, uint8_t brightness)
{
    return (uint8_t) (((uint16_t) value * (uint16_t) brightness) / 255u);
}

static void color_wheel(uint8_t pos, uint8_t brightness, uint8_t *r, uint8_t *g, uint8_t *b)
{
    pos = (uint8_t) (255u - pos);

    uint8_t rr;
    uint8_t gg;
    uint8_t bb;

    if (pos < 85u)
    {
        rr = (uint8_t) (255u - pos * 3u);
        gg = 0;
        bb = (uint8_t) (pos * 3u);
    }
    else if (pos < 170u)
    {
        pos = (uint8_t) (pos - 85u);
        rr = 0;
        gg = (uint8_t) (pos * 3u);
        bb = (uint8_t) (255u - pos * 3u);
    }
    else
    {
        pos = (uint8_t) (pos - 170u);
        rr = (uint8_t) (pos * 3u);
        gg = (uint8_t) (255u - pos * 3u);
        bb = 0;
    }

    *r = scale8(rr, brightness);
    *g = scale8(gg, brightness);
    *b = scale8(bb, brightness);
}

void rgb_led_show_boot_colors(void)
{
    for (uint32_t i = 0; i < RGB_LED_COUNT; i++)
    {
        uint8_t r;
        uint8_t g;
        uint8_t b;
        color_wheel((uint8_t) ((i * 256u) / RGB_LED_COUNT), RGB_LED_BOOT_BRIGHTNESS, &r, &g, &b);
        rt72_put_pixel(r, g, b);
    }

    // Reset code: keep DIN low for at least 80 us.
    sleep_us(120);
}
