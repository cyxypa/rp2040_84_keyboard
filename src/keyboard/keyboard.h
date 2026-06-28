#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdbool.h>

// Keyboard module entry point. It schedules matrix scans and updates key-event
// state when debounced keys change.

void keyboard_init(void);
bool keyboard_task(void);

#endif
