#include "game.h"
#include "player.h"
#include "map.h"

#include <omega/keyboard.h>


int manage_input(game_t *game)
{
	keyboard_event_refresh();
    if(keypressed(KEY_SHIFT))
    {
        invert_interrupt(game->map,game->player->position->x,game->player->position->y-1);
        invert_interrupt(game->map,game->player->position->x,game->player->position->y+1);
        invert_interrupt(game->map,game->player->position->x+1,game->player->position->y);
        invert_interrupt(game->map,game->player->position->x-1,game->player->position->y);

        if(check_win(game->map,game->player->position->x,game->player->position->y-1) || check_win(game->map,game->player->position->x,game->player->position->y+1) || check_win(game->map,game->player->position->x+1,game->player->position->y) || check_win(game->map,game->player->position->x-1,game->player->position->y))
		{
			return -1;
		}

    }
	if(keydown(KEY_MENU))
	{
		return 1;
	}

    position_t *position = game->player->position;

    int new_x = position->x;
    int new_y = position->y;
    if(keydown(KEY_UP))
	{
		new_y -=1;
	}
	if(keydown(KEY_DOWN))
	{
		new_y +=1;
	}
	if(keydown(KEY_LEFT))
	{
		new_x -=1;

	}
	if(keydown(KEY_RIGHT))
	{
		new_x +=1;
	}
    if((new_x != position->x || new_y != position->y))
    {
        if(!collide(game->map,new_x,new_y))
        {
            position->x = new_x;
            position->y = new_y;
        }

		if((game->player->position->x*16)-(game->camera->x*16) >=350)
		{
			game->camera->x += 20;
		}
		else if((game->player->position->x*16)-(game->camera->x*16) <=10)
		{
			game->camera->x -= 20;
		}
		else if((game->player->position->y*16)-(game->camera->y*16) >=200)
		{

			game->camera->y += 12;

		}
		else if((game->player->position->y*16)-(game->camera->y*16) <=5)
		{
			game->camera->y -= 12;
		}
    }
	return 0;



}

