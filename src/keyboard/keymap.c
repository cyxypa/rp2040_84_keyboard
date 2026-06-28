#include "keyboard/keymap.h"

#include "board_config.h"

// USB HID Keyboard/Keypad usage IDs used by the standard 8-byte boot keyboard
// report. Defining them locally keeps this module independent of TinyUSB enum
// naming changes.
#define KC_A 0x04u
#define KC_B 0x05u
#define KC_C 0x06u
#define KC_D 0x07u
#define KC_E 0x08u
#define KC_F 0x09u
#define KC_G 0x0Au
#define KC_H 0x0Bu
#define KC_I 0x0Cu
#define KC_J 0x0Du
#define KC_K 0x0Eu
#define KC_L 0x0Fu
#define KC_M 0x10u
#define KC_N 0x11u
#define KC_O 0x12u
#define KC_P 0x13u
#define KC_Q 0x14u
#define KC_R 0x15u
#define KC_S 0x16u
#define KC_T 0x17u
#define KC_U 0x18u
#define KC_V 0x19u
#define KC_W 0x1Au
#define KC_X 0x1Bu
#define KC_Y 0x1Cu
#define KC_Z 0x1Du
#define KC_1 0x1Eu
#define KC_2 0x1Fu
#define KC_3 0x20u
#define KC_4 0x21u
#define KC_5 0x22u
#define KC_6 0x23u
#define KC_7 0x24u
#define KC_8 0x25u
#define KC_9 0x26u
#define KC_0 0x27u
#define KC_ENTER 0x28u
#define KC_ESCAPE 0x29u
#define KC_BACKSPACE 0x2Au
#define KC_TAB 0x2Bu
#define KC_SPACE 0x2Cu
#define KC_MINUS 0x2Du
#define KC_EQUAL 0x2Eu
#define KC_LBRACKET 0x2Fu
#define KC_RBRACKET 0x30u
#define KC_BSLASH 0x31u
#define KC_SEMICOLON 0x33u
#define KC_APOSTROPHE 0x34u
#define KC_GRAVE 0x35u
#define KC_COMMA 0x36u
#define KC_PERIOD 0x37u
#define KC_SLASH 0x38u
#define KC_CAPSLOCK 0x39u
#define KC_F1 0x3Au
#define KC_F2 0x3Bu
#define KC_F3 0x3Cu
#define KC_F4 0x3Du
#define KC_F5 0x3Eu
#define KC_F6 0x3Fu
#define KC_F7 0x40u
#define KC_F8 0x41u
#define KC_F9 0x42u
#define KC_F10 0x43u
#define KC_F11 0x44u
#define KC_F12 0x45u
#define KC_DELETE 0x4Cu
#define KC_RIGHT 0x4Fu
#define KC_LEFT 0x50u
#define KC_DOWN 0x51u
#define KC_UP 0x52u

#define MOD_LCTRL  0x01u
#define MOD_LSHIFT 0x02u
#define MOD_LALT   0x04u
#define MOD_LGUI   0x08u
#define MOD_RCTRL  0x10u
#define MOD_RSHIFT 0x20u
#define MOD_RALT   0x40u
#define MOD_RGUI   0x80u

#define NO_ACTION   { KEY_ACTION_NONE, 0, 0 }
#define HID_KEY(k)  { KEY_ACTION_HID, (k), 0 }
#define MOD_KEY(m)  { KEY_ACTION_MODIFIER, 0, (m) }
#define FN_ACTION   { KEY_ACTION_FN, 0, 0 }

static const key_id_t physical_keymap[MATRIX_ROWS][MATRIX_COLS] = {
    // ROW0: ESC F1 F2 F3 F4 F5 F6 F7 F8 F9 F10 F11 F12 FUNC1 FUNC2 FUNC3 [EC11]
    {
        KEY_ESC, KEY_F1, KEY_F2, KEY_F3,
        KEY_F4, KEY_F5, KEY_F6, KEY_F7,
        KEY_F8, KEY_F9, KEY_F10, KEY_F11,
        KEY_F12, KEY_FUNC1, KEY_FUNC2, KEY_FUNC3, KEY_EC11
    },

    // ROW1: ` 1 2 3 4 5 6 7 8 9 0 - = Backspace [empty] FUNC4 [EC11]
    {
        KEY_GRAVE, KEY_1, KEY_2, KEY_3,
        KEY_4, KEY_5, KEY_6, KEY_7,
        KEY_8, KEY_9, KEY_0, KEY_MINUS,
        KEY_EQUAL, KEY_BACKSPACE, KEY_NONE, KEY_FUNC4, KEY_EC11
    },

    // ROW2: Tab Q W E R T Y U I O P [ ] \ [empty] FUNC5 [EC11]
    {
        KEY_TAB, KEY_Q, KEY_W, KEY_E,
        KEY_R, KEY_T, KEY_Y, KEY_U,
        KEY_I, KEY_O, KEY_P, KEY_LBRACKET,
        KEY_RBRACKET, KEY_BSLASH, KEY_NONE, KEY_FUNC5, KEY_EC11
    },

    // ROW3: Caps A S D F G H J K L ; ' [empty] Enter [empty] FUNC6 [EC11]
    {
        KEY_CAPSLOCK, KEY_A, KEY_S, KEY_D,
        KEY_F, KEY_G, KEY_H, KEY_J,
        KEY_K, KEY_L, KEY_SEMICOLON, KEY_APOSTROPHE,
        KEY_NONE, KEY_ENTER, KEY_NONE, KEY_FUNC6, KEY_EC11
    },

    // ROW4: LShift Z X C V B N M , . / [empty] RShift Up [empty] FUNC7 [EC11 push]
    {
        KEY_LSHIFT, KEY_Z, KEY_X, KEY_C,
        KEY_V, KEY_B, KEY_N, KEY_M,
        KEY_COMMA, KEY_PERIOD, KEY_SLASH, KEY_NONE,
        KEY_RSHIFT, KEY_UP, KEY_NONE, KEY_FUNC7, KEY_EC11
    },

    // ROW5: LCtrl Win LAlt [empty] [empty] Space [empty] [empty] [empty] RAlt Fn RCtrl Left Down [empty] Right [EC11]
    {
        KEY_LCTRL, KEY_WIN, KEY_LALT, KEY_NONE,
        KEY_NONE, KEY_SPACE, KEY_NONE, KEY_NONE,
        KEY_NONE, KEY_RALT, KEY_FN, KEY_RCTRL,
        KEY_LEFT, KEY_DOWN, KEY_NONE, KEY_RIGHT, KEY_EC11
    }
};

static const key_action_t key_actions[KEY_ID_COUNT] = {
    [KEY_NONE] = NO_ACTION,
    [KEY_ESC] = HID_KEY(KC_ESCAPE),
    [KEY_F1] = HID_KEY(KC_F1),
    [KEY_F2] = HID_KEY(KC_F2),
    [KEY_F3] = HID_KEY(KC_F3),
    [KEY_F4] = HID_KEY(KC_F4),
    [KEY_F5] = HID_KEY(KC_F5),
    [KEY_F6] = HID_KEY(KC_F6),
    [KEY_F7] = HID_KEY(KC_F7),
    [KEY_F8] = HID_KEY(KC_F8),
    [KEY_F9] = HID_KEY(KC_F9),
    [KEY_F10] = HID_KEY(KC_F10),
    [KEY_F11] = HID_KEY(KC_F11),
    [KEY_F12] = HID_KEY(KC_F12),
    [KEY_FUNC1] = HID_KEY(KC_DELETE), // key_func1 remains Delete.
    [KEY_FUNC2] = NO_ACTION,
    [KEY_FUNC3] = NO_ACTION,
    [KEY_GRAVE] = HID_KEY(KC_GRAVE),
    [KEY_1] = HID_KEY(KC_1),
    [KEY_2] = HID_KEY(KC_2),
    [KEY_3] = HID_KEY(KC_3),
    [KEY_4] = HID_KEY(KC_4),
    [KEY_5] = HID_KEY(KC_5),
    [KEY_6] = HID_KEY(KC_6),
    [KEY_7] = HID_KEY(KC_7),
    [KEY_8] = HID_KEY(KC_8),
    [KEY_9] = HID_KEY(KC_9),
    [KEY_0] = HID_KEY(KC_0),
    [KEY_MINUS] = HID_KEY(KC_MINUS),
    [KEY_EQUAL] = HID_KEY(KC_EQUAL),
    [KEY_BACKSPACE] = HID_KEY(KC_BACKSPACE),
    [KEY_FUNC4] = NO_ACTION,
    [KEY_TAB] = HID_KEY(KC_TAB),
    [KEY_Q] = HID_KEY(KC_Q),
    [KEY_W] = HID_KEY(KC_W),
    [KEY_E] = HID_KEY(KC_E),
    [KEY_R] = HID_KEY(KC_R),
    [KEY_T] = HID_KEY(KC_T),
    [KEY_Y] = HID_KEY(KC_Y),
    [KEY_U] = HID_KEY(KC_U),
    [KEY_I] = HID_KEY(KC_I),
    [KEY_O] = HID_KEY(KC_O),
    [KEY_P] = HID_KEY(KC_P),
    [KEY_LBRACKET] = HID_KEY(KC_LBRACKET),
    [KEY_RBRACKET] = HID_KEY(KC_RBRACKET),
    [KEY_BSLASH] = HID_KEY(KC_BSLASH),
    [KEY_FUNC5] = NO_ACTION, // key_func5 only toggles tell_me display state.
    [KEY_CAPSLOCK] = HID_KEY(KC_CAPSLOCK),
    [KEY_A] = HID_KEY(KC_A),
    [KEY_S] = HID_KEY(KC_S),
    [KEY_D] = HID_KEY(KC_D),
    [KEY_F] = HID_KEY(KC_F),
    [KEY_G] = HID_KEY(KC_G),
    [KEY_H] = HID_KEY(KC_H),
    [KEY_J] = HID_KEY(KC_J),
    [KEY_K] = HID_KEY(KC_K),
    [KEY_L] = HID_KEY(KC_L),
    [KEY_SEMICOLON] = HID_KEY(KC_SEMICOLON),
    [KEY_APOSTROPHE] = HID_KEY(KC_APOSTROPHE),
    [KEY_ENTER] = HID_KEY(KC_ENTER),
    [KEY_FUNC6] = NO_ACTION,
    [KEY_LSHIFT] = MOD_KEY(MOD_LSHIFT),
    [KEY_Z] = HID_KEY(KC_Z),
    [KEY_X] = HID_KEY(KC_X),
    [KEY_C] = HID_KEY(KC_C),
    [KEY_V] = HID_KEY(KC_V),
    [KEY_B] = HID_KEY(KC_B),
    [KEY_N] = HID_KEY(KC_N),
    [KEY_M] = HID_KEY(KC_M),
    [KEY_COMMA] = HID_KEY(KC_COMMA),
    [KEY_PERIOD] = HID_KEY(KC_PERIOD),
    [KEY_SLASH] = HID_KEY(KC_SLASH),
    [KEY_RSHIFT] = MOD_KEY(MOD_RSHIFT),
    [KEY_UP] = HID_KEY(KC_UP),
    [KEY_FUNC7] = NO_ACTION,
    [KEY_LCTRL] = MOD_KEY(MOD_LCTRL),
    [KEY_WIN] = MOD_KEY(MOD_LGUI),
    [KEY_LALT] = MOD_KEY(MOD_LALT),
    [KEY_SPACE] = HID_KEY(KC_SPACE),
    [KEY_RALT] = MOD_KEY(MOD_RALT),
    [KEY_FN] = FN_ACTION, // Internal Fn lock control; never sent as HID.
    [KEY_RCTRL] = MOD_KEY(MOD_RCTRL),
    [KEY_LEFT] = HID_KEY(KC_LEFT),
    [KEY_DOWN] = HID_KEY(KC_DOWN),
    [KEY_RIGHT] = HID_KEY(KC_RIGHT),
    [KEY_EC11] = NO_ACTION
};

static const char *const key_labels[KEY_ID_COUNT] = {
    [KEY_NONE] = "NONE",
    [KEY_ESC] = "ESC",
    [KEY_F1] = "F1",
    [KEY_F2] = "F2",
    [KEY_F3] = "F3",
    [KEY_F4] = "F4",
    [KEY_F5] = "F5",
    [KEY_F6] = "F6",
    [KEY_F7] = "F7",
    [KEY_F8] = "F8",
    [KEY_F9] = "F9",
    [KEY_F10] = "F10",
    [KEY_F11] = "F11",
    [KEY_F12] = "F12",
    [KEY_FUNC1] = "DEL",
    [KEY_FUNC2] = "FUNC2",
    [KEY_FUNC3] = "FUNC3",
    [KEY_GRAVE] = "GRAVE",
    [KEY_1] = "1",
    [KEY_2] = "2",
    [KEY_3] = "3",
    [KEY_4] = "4",
    [KEY_5] = "5",
    [KEY_6] = "6",
    [KEY_7] = "7",
    [KEY_8] = "8",
    [KEY_9] = "9",
    [KEY_0] = "0",
    [KEY_MINUS] = "MINUS",
    [KEY_EQUAL] = "EQUAL",
    [KEY_BACKSPACE] = "BSPC",
    [KEY_FUNC4] = "FUNC4",
    [KEY_TAB] = "TAB",
    [KEY_Q] = "Q",
    [KEY_W] = "W",
    [KEY_E] = "E",
    [KEY_R] = "R",
    [KEY_T] = "T",
    [KEY_Y] = "Y",
    [KEY_U] = "U",
    [KEY_I] = "I",
    [KEY_O] = "O",
    [KEY_P] = "P",
    [KEY_LBRACKET] = "LBRK",
    [KEY_RBRACKET] = "RBRK",
    [KEY_BSLASH] = "BSLS",
    [KEY_FUNC5] = "FUNC5",
    [KEY_CAPSLOCK] = "CAPS",
    [KEY_A] = "A",
    [KEY_S] = "S",
    [KEY_D] = "D",
    [KEY_F] = "F",
    [KEY_G] = "G",
    [KEY_H] = "H",
    [KEY_J] = "J",
    [KEY_K] = "K",
    [KEY_L] = "L",
    [KEY_SEMICOLON] = "SCLN",
    [KEY_APOSTROPHE] = "APOS",
    [KEY_ENTER] = "ENTER",
    [KEY_FUNC6] = "FUNC6",
    [KEY_LSHIFT] = "LSFT",
    [KEY_Z] = "Z",
    [KEY_X] = "X",
    [KEY_C] = "C",
    [KEY_V] = "V",
    [KEY_B] = "B",
    [KEY_N] = "N",
    [KEY_M] = "M",
    [KEY_COMMA] = "COMM",
    [KEY_PERIOD] = "DOT",
    [KEY_SLASH] = "SLSH",
    [KEY_RSHIFT] = "RSFT",
    [KEY_UP] = "UP",
    [KEY_FUNC7] = "FUNC7",
    [KEY_LCTRL] = "LCTL",
    [KEY_WIN] = "WIN",
    [KEY_LALT] = "LALT",
    [KEY_SPACE] = "SPC",
    [KEY_RALT] = "RALT",
    [KEY_FN] = "FN",
    [KEY_RCTRL] = "RCTL",
    [KEY_LEFT] = "LEFT",
    [KEY_DOWN] = "DOWN",
    [KEY_RIGHT] = "RIGHT",
    [KEY_EC11] = "EC11"
};

key_id_t keymap_get_key(uint8_t row, uint8_t col)
{
    if (row >= MATRIX_ROWS || col >= MATRIX_COLS)
    {
        return KEY_NONE;
    }

    return physical_keymap[row][col];
}

key_action_t keymap_get_action(key_id_t key)
{
    static const key_action_t empty_action = NO_ACTION;

    if (key >= KEY_ID_COUNT)
    {
        return empty_action;
    }

    return key_actions[key];
}

const char *keymap_get_label(key_id_t key)
{
    if (key >= KEY_ID_COUNT || key_labels[key] == 0)
    {
        return "NONE";
    }

    return key_labels[key];
}
