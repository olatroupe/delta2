#include <omega/display.h>
#include <omega/keyboard.h>
#include <omega/tmu.h>
#include "menu.h"
#include "utils.h"
#include "game.h"

map_named_t *maps[15];

extern map_t lvl1;
extern map_t lvl2;
extern map_t lvl3;
extern map_t lvl4;
extern map_t lvl_beggining;
extern map_t lvl_secret;
extern map_t lvl_mishap;
extern map_t lvl_walk;
//here come codes

extern int seconds;
extern int minutes;
extern int ds;
int numberofmaps;
extern image_t menu_banner;
void difficulty_to_string(char *string, int difficulty)
{
    for(int i=0;i<difficulty;i++)
    {
        string[i] = '-';
    }
    string[difficulty] = '\0';
}
int sel=0;
int menu()
{

    numberofmaps = 0;
	game_t game;

	map_named_t lvl_beggining_named;
	char *name_lvl_beggining_named = "Warming up";
	lvl_beggining_named.difficulty = 1;
	lvl_beggining_named.name = name_lvl_beggining_named;
	lvl_beggining_named.map = &lvl_beggining;
	maps[numberofmaps] = &lvl_beggining_named;
	numberofmaps+=1;

	map_named_t lvl_secret_named;
	char *name_lvl_secret_named = "Hidden blocks";
	lvl_secret_named.difficulty = 1;
	lvl_secret_named.name = name_lvl_secret_named;
	lvl_secret_named.map = &lvl_secret;
	maps[numberofmaps] = &lvl_secret_named;
	numberofmaps+=1;

	map_named_t lvl_3;
	char *name3 = "Fateful choice";
	lvl_3.name = name3;
    lvl_3.difficulty = 2;
	lvl_3.map = &lvl3;
	maps[numberofmaps] = &lvl_3;
    numberofmaps+=1;

	map_named_t lvl_walk_named;
	char *name_walk = "Goin' for a walk...";
	lvl_walk_named.name = name_walk;
    lvl_walk_named.difficulty = 3;
	lvl_walk_named.map = &lvl_walk;
	maps[numberofmaps] = &lvl_walk_named;
    numberofmaps+=1;

	map_named_t lvl_mishap_named;
	char *name_mishap = "Mishap";
	lvl_mishap_named.name = name_mishap;
    lvl_mishap_named.difficulty = 3;
	lvl_mishap_named.map = &lvl_mishap;
	maps[numberofmaps] = &lvl_mishap_named;
    numberofmaps+=1;

	map_named_t lvl_1;
	char *name = "Prison break";
	lvl_1.name = name;
    lvl_1.difficulty = 4;
	lvl_1.map = &lvl1;
	maps[numberofmaps] = &lvl_1;
    numberofmaps+=1;

	map_named_t lvl_4;
	char *name4 = "Upheaval";
    lvl_4.difficulty = 4;
	lvl_4.name = name4;
	lvl_4.map = &lvl4;
	maps[numberofmaps] = &lvl_4;
    numberofmaps+=1;

	map_named_t lvl_2;
	char *name2 = "Test map";
	lvl_2.name = name2;
    lvl_2.difficulty = 5;
	lvl_2.map = &lvl2;
	maps[numberofmaps] = &lvl_2;
    numberofmaps+=1;

	//here add level



	map_t curmap;
	game.map = &curmap;
	

	player_t player;
	position_t pos;
	
	player.position = &pos;
	game.player = &player;

	game.playing = 1;
	
	position_t camera;
	camera.x = 0;
	camera.y = 0;
	game.camera = &camera;

	game.minutes = &minutes;
	game.seconds = &seconds;
	game.ds = &ds;

    
    while(!keydown(KEY_SHIFT))
    {

        dclear(C_BLACK);
        dimage(150,30,&menu_banner);
        char *name = maps[sel]->name;
        char diff[5];
        difficulty_to_string(diff,maps[sel]->difficulty);
        print_center(diff,110);
        if(sel == 0)
        {
            dprintf(198-((get_string_length(name)+6)/2)*8,140,C_WHITE,"   %s  >",name);      
        }
        else if(sel+1==numberofmaps)
        {
            dprintf(198-((get_string_length(name)+6)/2)*8,140,C_WHITE,"<  %s",name);
        }
        else
        {
            dprintf(198-((get_string_length(name)+6)/2)*8,140,C_WHITE,"<  %s  >",name);
        }
        
        print_center("GAME BY BATO (POTTER & CO.)",200);
        dupdate();

        keyboard_event_refresh();
        if(keypressed(KEY_RIGHT) && sel+1!=numberofmaps)
        {
            sel+=1;
        }
        if(keypressed(KEY_LEFT) && sel+1!=1)
        {
            sel-=1;
        }
        if(keypressed(KEY_EXIT))
        {
            return -2;
        }

    }
	loadlevel(game.map,maps[sel]->map);
    return start_game(&game);


}
void win_screen(int minutes, int seconds, int ds)
{
    while(!keydown(KEY_EXIT))
    {
        dclear(C_BLACK);
        char *message;
        if(minutes < 1 )
        {
            message = "Well, good job !";
        }
        else if (minutes>1)
        {
            message = "More than 2'... Please, what's that ?";
        }
        else if (seconds <= 30)
        {
            message = "Not bad. Not good. But kinda cool.";
        }
        else
        {
            message = "Boring. More than 1'30 ?";
        }
        print_center(message,170);
        dprintf(170,112,C_WHITE,"%i:%i:%i", minutes, seconds, ds);

        dupdate();
    }

}