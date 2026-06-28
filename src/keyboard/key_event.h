#ifndef KEY_EVENT_H
#define KEY_EVENT_H

#include <stdbool.h>
#include <stdint.h>

#include "keyboard/keymap.h"

// Converts debounced matrix states into edge events and simple pressed-key
// summaries for firmware features that must react once per key press.

void key_event_init(void);
void key_event_update_from_matrix(void);
void key_event_clear_edges(void);

bool key_event_pressed_edge(key_id_t key);
bool key_event_released_edge(key_id_t key);
uint8_t key_event_pressed_count(void);
key_id_t key_event_last_pressed_key(void);
const char *key_event_last_pressed_label(void);

#endif
