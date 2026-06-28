#ifndef OLED_ASSETS_H
#define OLED_ASSETS_H

#include <stdint.h>
#include "oled.h"

#define OLED_START_FRAME_COUNT 81u
#define OLED_FN_LOCK_FRAME_COUNT 11u
#define OLED_TELL_ME_FRAME_COUNT 11u

extern const uint8_t oled_start_frames[OLED_START_FRAME_COUNT][OLED_FRAME_BYTES];
extern const uint16_t oled_start_frame_ms[OLED_START_FRAME_COUNT];

extern const uint8_t oled_fn_lock_frames[OLED_FN_LOCK_FRAME_COUNT][OLED_FRAME_BYTES];
extern const uint16_t oled_fn_lock_frame_ms[OLED_FN_LOCK_FRAME_COUNT];

extern const uint8_t oled_tell_me_frames[OLED_TELL_ME_FRAME_COUNT][OLED_FRAME_BYTES];
extern const uint16_t oled_tell_me_frame_ms[OLED_TELL_ME_FRAME_COUNT];

extern const uint8_t oled_caps_lock_frame[OLED_FRAME_BYTES];

#endif
