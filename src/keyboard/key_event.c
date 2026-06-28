#include "keyboard/key_event.h"

#include <string.h>

#include "board_config.h"
#include "keyboard/matrix.h"

static bool previous_state[MATRIX_ROWS][MATRIX_COLS];
static bool pressed_edges[KEY_ID_COUNT];
static bool released_edges[KEY_ID_COUNT];
static uint8_t pressed_count;
static key_id_t last_pressed_key = KEY_NONE;

void key_event_init(void)
{
    memset(previous_state, 0, sizeof(previous_state));
    key_event_clear_edges();
    pressed_count = 0;
    last_pressed_key = KEY_NONE;
}

void key_event_clear_edges(void)
{
    memset(pressed_edges, 0, sizeof(pressed_edges));
    memset(released_edges, 0, sizeof(released_edges));
}

void key_event_update_from_matrix(void)
{
    key_event_clear_edges();
    pressed_count = 0;

    for (uint8_t r = 0; r < MATRIX_ROWS; r++)
    {
        for (uint8_t c = 0; c < MATRIX_COLS; c++)
        {
            const bool pressed = matrix_is_pressed(r, c);
            const bool was_pressed = previous_state[r][c];
            const key_id_t key = keymap_get_key(r, c);

            if (pressed)
            {
                pressed_count++;
            }

            if (key < KEY_ID_COUNT)
            {
                if (pressed && !was_pressed)
                {
                    pressed_edges[key] = true;
                    last_pressed_key = key;
                }
                else if (!pressed && was_pressed)
                {
                    released_edges[key] = true;
                }
            }

            previous_state[r][c] = pressed;
        }
    }
}

bool key_event_pressed_edge(key_id_t key)
{
    return key < KEY_ID_COUNT && pressed_edges[key];
}

bool key_event_released_edge(key_id_t key)
{
    return key < KEY_ID_COUNT && released_edges[key];
}

uint8_t key_event_pressed_count(void)
{
    return pressed_count;
}

key_id_t key_event_last_pressed_key(void)
{
    return last_pressed_key;
}

const char *key_event_last_pressed_label(void)
{
    return keymap_get_label(last_pressed_key);
}
