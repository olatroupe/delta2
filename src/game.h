#pragma once
#include "player.h"
#include "map.h"

#include <stdint.h>

typedef struct
{
    map_t *map;
    player_t *player;
    position_t *camera;
    uint8_t playing;

    int *minutes;
    int *seconds;
    int *ds;
} game_t;

int start_game(game_t *game);