#pragma once

#include <stdint.h>
#include <omega/display.h>
#include "player.h"
#define PLAYER_TILE 14

typedef struct 
{
    uint16_t height;
    uint16_t width;

    uint16_t tiles[1600];
} map_t;

typedef struct
{
    int id;
    int rotation;
} tile_t;

void draw_map(int xcamera, int ycamera,map_t *lvl, player_t *player);
void loadlevel(map_t *dest, map_t *src);
int map_index(map_t *map, int x, int y);
void entrypoint(map_t *map, position_t *camera, position_t *position);
void get_tile(tile_t *tile,int id);
int collide(map_t *map, int x, int y);
void invert_interrupt(map_t *map,int x, int y);
void replace_tile(map_t *map,int base, int replace);
void replace_tile_duo(map_t *map,int base1, int replace1, int base2, int replace2);
int check_win(map_t *map, int x, int y);
