#include "oled/oled_anim.h"

#include <stddef.h>

static uint64_t ms_to_us(uint16_t ms)
{
    return (uint64_t) ms * 1000ull;
}

void oled_anim_player_init(oled_anim_player_t *player)
{
    if (player == NULL)
    {
        return;
    }

    player->animation = NULL;
    player->frame_index = 0;
    player->next_frame_us = 0;
    player->finished = true;
}

const uint8_t *oled_anim_player_start(oled_anim_player_t *player,
                                      const oled_animation_t *animation,
                                      uint64_t now_us)
{
    if (player == NULL || animation == NULL || animation->frame_count == 0u)
    {
        return NULL;
    }

    player->animation = animation;
    player->frame_index = 0;
    player->finished = false;
    player->next_frame_us = now_us + ms_to_us(animation->frame_ms[0]);

    return animation->frames[0];
}

const uint8_t *oled_anim_player_update(oled_anim_player_t *player, uint64_t now_us)
{
    if (player == NULL || player->animation == NULL || player->finished ||
        now_us < player->next_frame_us)
    {
        return NULL;
    }

    const oled_animation_t *animation = player->animation;

    player->frame_index++;
    if (player->frame_index >= animation->frame_count)
    {
        if (animation->loop)
        {
            player->frame_index = 0;
        }
        else
        {
            player->finished = true;
            return NULL;
        }
    }

    player->next_frame_us = now_us + ms_to_us(animation->frame_ms[player->frame_index]);
    return animation->frames[player->frame_index];
}

bool oled_anim_player_finished(const oled_anim_player_t *player)
{
    return player == NULL || player->finished;
}
