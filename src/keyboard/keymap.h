#ifndef KEYMAP_H
#define KEYMAP_H

#include <stdint.h>

// Key identity and action mapping. Physical matrix positions map to key IDs;
// key IDs then map to HID usages, modifiers, or firmware-internal actions.

typedef enum
{
    KEY_NONE = 0,
    KEY_ESC,
    KEY_F1,
    KEY_F2,
    KEY_F3,
    KEY_F4,
    KEY_F5,
    KEY_F6,
    KEY_F7,
    KEY_F8,
    KEY_F9,
    KEY_F10,
    KEY_F11,
    KEY_F12,
    KEY_FUNC1,
    KEY_FUNC2,
    KEY_FUNC3,
    KEY_GRAVE,
    KEY_1,
    KEY_2,
    KEY_3,
    KEY_4,
    KEY_5,
    KEY_6,
    KEY_7,
    KEY_8,
    KEY_9,
    KEY_0,
    KEY_MINUS,
    KEY_EQUAL,
    KEY_BACKSPACE,
    KEY_FUNC4,
    KEY_TAB,
    KEY_Q,
    KEY_W,
    KEY_E,
    KEY_R,
    KEY_T,
    KEY_Y,
    KEY_U,
    KEY_I,
    KEY_O,
    KEY_P,
    KEY_LBRACKET,
    KEY_RBRACKET,
    KEY_BSLASH,
    KEY_FUNC5,
    KEY_CAPSLOCK,
    KEY_A,
    KEY_S,
    KEY_D,
    KEY_F,
    KEY_G,
    KEY_H,
    KEY_J,
    KEY_K,
    KEY_L,
    KEY_SEMICOLON,
    KEY_APOSTROPHE,
    KEY_ENTER,
    KEY_FUNC6,
    KEY_LSHIFT,
    KEY_Z,
    KEY_X,
    KEY_C,
    KEY_V,
    KEY_B,
    KEY_N,
    KEY_M,
    KEY_COMMA,
    KEY_PERIOD,
    KEY_SLASH,
    KEY_RSHIFT,
    KEY_UP,
    KEY_FUNC7,
    KEY_LCTRL,
    KEY_WIN,
    KEY_LALT,
    KEY_SPACE,
    KEY_RALT,
    KEY_FN,
    KEY_RCTRL,
    KEY_LEFT,
    KEY_DOWN,
    KEY_RIGHT,
    KEY_EC11,
    KEY_ID_COUNT
} key_id_t;

typedef enum
{
    KEY_ACTION_NONE = 0,
    KEY_ACTION_HID,
    KEY_ACTION_MODIFIER,
    KEY_ACTION_FN
} key_action_type_t;

typedef struct
{
    key_action_type_t type;
    uint8_t keycode;
    uint8_t modifier;
} key_action_t;

key_id_t keymap_get_key(uint8_t row, uint8_t col);
key_action_t keymap_get_action(key_id_t key);
const char *keymap_get_label(key_id_t key);

#endif
