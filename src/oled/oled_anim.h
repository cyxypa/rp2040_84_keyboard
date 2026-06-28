#ifndef OLED_ANIM_H
#define OLED_ANIM_H

#include <stdbool.h>
#include <stdint.h>

#include "oled/oled.h"

// Generic OLED bitmap animation player. It owns only frame index/timing state;
// display priority and SSD1306 I/O are handled by other modules.

typedef struct
{
    const uint8_t (*frames)[OLED_FRAME_BYTES];
    const uint16_t *frame_ms;
    uint16_t frame_count;
    bool loop;
} oled_animation_t;

typedef struct
{
    const oled_animation_t *animation;
    uint16_t frame_index;
    uint64_t next_frame_us;
    bool finished;
} oled_anim_player_t;

void oled_anim_player_init(oled_anim_player_t *player);
const uint8_t *oled_anim_player_start(oled_anim_player_t *player,
                                      const oled_animation_t *animation,
                                      uint64_t now_us);
const uint8_t *oled_anim_player_update(oled_anim_player_t *player, uint64_t now_us);
bool oled_anim_player_finished(const oled_anim_player_t *player);

#endif
