#include <omega/display.h>
#include <omega/keyboard.h>
#include <omega/tmu.h>

#include "menu.h"
#include "map.h"
#include "player.h"
#include "game.h"
#include "input.h"
#include "utils.h"



extern image_t tile013;


int ds;
int seconds;
int minutes;

int callback_continue(void)
{
	ds += 1;
	if(ds == 10)
	{
		ds=0;
		seconds+=1;
	}
	if(seconds == 60)
	{
		seconds = 0;
		minutes += 1;
	}
	
	return TIMER_CONTINUE;

}
// Return codes from menu : 
// -1 : Display win screen and continue
// 1 : Reload the menu
// -2 : Quit the game

int main(void)
{

	while(1)
	{
		int back = menu();
		if(back==-1)
		{
			win_screen(minutes,seconds,ds);
		}
		if(back==-2)
		{
			return 1;
		}
		
	}

	return 1;
}
int start_game(game_t *game)
{
	int timer = timer_new(100,callback_continue);
	ds = 0;
	seconds = 0;
	minutes = 0;

	entrypoint(game->map,game->camera,game->player->position);
	
	while(game->playing)
	{
		timer_start(timer);
		int in = manage_input(game);
		// returns in case of end or manual exit
		if(in)
		{
			timer_stop(timer);
			return in;
		}

		dclear(C_BLACK);
		draw_map(game->camera->x,game->camera->y,game->map,game->player);
		dimage((game->player->position->x*16)-(game->camera->x*16),(game->player->position->y*16)-(game->camera->y*16),&tile013);
		
		dprintf(1,1,C_WHITE, "%i:%i:%i",minutes, seconds,ds);

		print_message(1, 0, 3, "Meh. One minute has already passed.", minutes, seconds);
		print_message(1, 30, 3, "You'd make a bad speedrunner...", minutes, seconds);
		print_message(2, 0, 3,"Two minutes ? Are you kidding me ?", minutes, seconds);

		dupdate();

		timer_wait(timer);

	}
	timer_stop(timer);

	return 0;
}

