#include "keyboard/matrix.h"

#include <string.h>

#include "hardware/gpio.h"
#include "pico/stdlib.h"

static const uint8_t col_pins[MATRIX_COLS] = MATRIX_COL_PINS;
static const uint8_t row_pins[MATRIX_ROWS] = MATRIX_ROW_PINS;

static bool stable_state[MATRIX_ROWS][MATRIX_COLS];
static bool raw_last[MATRIX_ROWS][MATRIX_COLS];
static uint8_t debounce_count[MATRIX_ROWS][MATRIX_COLS];

void matrix_init(void)
{
    memset(stable_state, 0, sizeof(stable_state));
    memset(raw_last, 0, sizeof(raw_last));
    memset(debounce_count, 0, sizeof(debounce_count));

    for (uint8_t c = 0; c < MATRIX_COLS; c++)
    {
        gpio_init(col_pins[c]);
        gpio_set_dir(col_pins[c], GPIO_OUT);
        gpio_put(col_pins[c], 0);
    }

    for (uint8_t r = 0; r < MATRIX_ROWS; r++)
    {
        gpio_init(row_pins[r]);
        gpio_set_dir(row_pins[r], GPIO_IN);
        gpio_pull_down(row_pins[r]);
    }
}

static void matrix_scan_raw(bool raw[MATRIX_ROWS][MATRIX_COLS])
{
    for (uint8_t r = 0; r < MATRIX_ROWS; r++)
    {
        for (uint8_t c = 0; c < MATRIX_COLS; c++)
        {
            raw[r][c] = false;
        }
    }

    for (uint8_t c = 0; c < MATRIX_COLS; c++)
    {
        gpio_put(col_pins[c], 1);
        sleep_us(MATRIX_COL_SETTLE_US);

        for (uint8_t r = 0; r < MATRIX_ROWS; r++)
        {
            raw[r][c] = gpio_get(row_pins[r]);
        }

        gpio_put(col_pins[c], 0);
        sleep_us(2);
    }
}

bool matrix_debounce_update(void)
{
    bool raw[MATRIX_ROWS][MATRIX_COLS];
    bool changed = false;

    matrix_scan_raw(raw);

    for (uint8_t r = 0; r < MATRIX_ROWS; r++)
    {
        for (uint8_t c = 0; c < MATRIX_COLS; c++)
        {
            if (raw[r][c] == stable_state[r][c])
            {
                raw_last[r][c] = raw[r][c];
                debounce_count[r][c] = 0;
                continue;
            }

            if (raw[r][c] != raw_last[r][c])
            {
                raw_last[r][c] = raw[r][c];
                debounce_count[r][c] = 1;
                continue;
            }

            if (debounce_count[r][c] < MATRIX_DEBOUNCE_TICKS)
            {
                debounce_count[r][c]++;
            }

            if (debounce_count[r][c] >= MATRIX_DEBOUNCE_TICKS)
            {
                stable_state[r][c] = raw[r][c];
                debounce_count[r][c] = 0;
                changed = true;
            }
        }
    }

    return changed;
}

bool matrix_is_pressed(uint8_t row, uint8_t col)
{
    if (row >= MATRIX_ROWS || col >= MATRIX_COLS)
    {
        return false;
    }

    return stable_state[row][col];
}
