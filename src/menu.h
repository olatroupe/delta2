#include "map.h"
#include "game.h"

typedef struct 
{
    char *name;
    int difficulty;
    map_t *map;
} map_named_t;

int menu();
void win_screen(int minutes, int seconds, int ds);