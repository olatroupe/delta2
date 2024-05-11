#include <omega/display.h>
#include <omega/utils.h>
#include <omega/keyboard.h>
#include "map.h"
#include "player.h"
#include "menu.h"

extern image_t tile000;
extern image_t tile001;
extern image_t tile002;
extern image_t tile003;
extern image_t tile004;
extern image_t tile005;
extern image_t tile006;
extern image_t tile007;
extern image_t tile008;
extern image_t tile009;
extern image_t tile010;
extern image_t tile011;
extern image_t tile012;
extern image_t tile013;
extern image_t tile014;
extern image_t tile015;
extern image_t tile021;
extern image_t tile023;
extern image_t tile024;
extern image_t tile124;
extern image_t tile025;
extern image_t tile026;
extern image_t tile027;
extern image_t tile028;
extern image_t tile029;
extern image_t tile129;
image_t *rot;

void get_tile(tile_t *tile,int id)
{
    if(id<1000)
    {
        tile->id = id;
        tile->rotation = 0;
    }
    else
    {
        int add;
        if(id>=3000) add=3000;
        else if(id>=2000) add=2000;
        else add=1000;
        tile->id = id-add;
        tile->rotation = add/1000;

    }
}
image_t *id_to_tile(int id)
{
    image_t *final;
    if(id<1000)
    {
        id -= 1;
    }
    else
    {
        int add;
        if(id>=3000) add=3000;
        else if(id>=2000) add=2000;
        else add=1000;
        image_t *base = id_to_tile(id-add);
        uint32_t addr = (uint32_t)base;

        return (image_t *) (addr + (0x3060*(add/1000)));
    }
    if(id==0) final = &tile000;
    if(id==1) final = &tile001;
    if(id==2) final = &tile002;
    if(id==3) final = &tile003;
    if(id==4) final = &tile004;
    if(id==5) final = &tile005;
    if(id==6) final = &tile006;
    if(id==7) final = &tile007;
    if(id==8) final = &tile008;
    if(id==9) final = &tile009;
    if(id==10) final = &tile010;
    if(id==11) final = &tile011;
    if(id==12) final = &tile012;
    if(id==13) final = &tile013;
    if(id==14) final = &tile014;
    if(id==15) final = &tile015;
    if(id==21) final = &tile021;
    if(id==23) final = &tile023;
    if(id==24) final = &tile024;
    if(id==25) final = &tile025;
    if(id==26) final = &tile026;
    if(id==27) final = &tile027;
    if(id==28) final = &tile028;
    if(id==29) final = &tile029;

    return final;

}

void draw_map(int xcamera, int ycamera,map_t *lvl, player_t *player)
{
    int x = player->position->x;
    int y = player->position->y;
	for(int i=0;i<lvl->height;i++)
	{
		for(int j=0;j<lvl->width;j++)
		{
            if(j>=x-2 && j<=x+2)
            {
                if(i>=y-2 && i<=y+2)
                {
                    dimage((j*16)-(xcamera*16),(i*16)-(ycamera*16),id_to_tile(lvl->tiles[i*lvl->width + j]));
                }
            }
			
		}
	}
}
void loadlevel(map_t *dest, map_t *src)
{
	dest->height = src-> height;
	dest->width = src-> width;
	for(int i=0;i<dest->height * dest->width;i++)
	{
		dest->tiles[i] = src->tiles[i];
	}
}
int map_index(map_t *map, int x, int y)
{
    return y*map->width+x;
}
void entrypoint(map_t *map, position_t *camera, position_t *position)
{
    for(int x=0;x<map->width;x++)
    {
        for(int y=0;y<map->height;y++)
        {
            if(map->tiles[map_index(map,x,y)] == 14)
            {
                position->x = x;
				position->y = y;
                camera->x = x-12;
                camera->y = y-7;

                if(camera->x>map->width)
                {
                    camera->x = map->width;
                }
                if(camera->x<0)
                {
                    camera->x = 0;
                }

                if(camera->y>map->height)
                {
                    camera->x = map->height;
                }
                if(camera->y<0)
                {
                    camera->y = 0;
                }
				map->tiles[map_index(map,x,y)] = 25;
            }
        }
    }
}
int collide(map_t *map, int x, int y)
{
    tile_t tile;
    get_tile(&tile, map->tiles[map_index(map,x,y)]);
    if(!(tile.id>=24 && tile.id<=29))
    {
        return 1;
    }
    return 0;
}
int check_win(map_t *map, int x, int y)
{
    tile_t tile;
    get_tile(&tile, map->tiles[map_index(map,x,y)]);  
    if(tile.id == 30)
    {
        return 1;
    }
    return 0;
}
void invert_interrupt(map_t *map,int x, int y)
{
    tile_t tile;
    get_tile(&tile, map->tiles[map_index(map,x,y)]);
    if(tile.id == 1 || tile.id == 3 || tile.id == 4|| tile.id == 6|| tile.id == 7|| tile.id == 9|| tile.id == 10|| tile.id == 15|| tile.id == 16|| tile.id == 22)
    {
        if(tile.id == 22)
        {
            map->tiles[map_index(map,x,y)] = 1;
            replace_tile_duo(map,2,24,24,2);
        }
        else if(tile.id == 1)
        {
            map->tiles[map_index(map,x,y)] = 22;
            replace_tile_duo(map,2,24,24,2);
        }
        else if(tile.id == 3 || tile.id == 6||  tile.id == 9 || tile.id == 15)
        {
            map->tiles[map_index(map,x,y)] = tile.id+1;
            switch(tile.id)
            {
                case 3:
                    replace_tile_duo(map,5,28,28,5);
                    break;
                case 6:
                    replace_tile_duo(map,8,27,27,8);
                    break;
                case 9:
                    replace_tile_duo(map,11,26,26,11);
                    break;
                case 15:
                    replace_tile_duo(map,12,29,29,12);
                    break;
            }
            
        }
        else
        {
            map->tiles[map_index(map,x,y)] = tile.id-1;
            switch(tile.id)
            {
                case 4:
                    replace_tile_duo(map,5,28,28,5);
                    break;
                case 7:
                    replace_tile_duo(map,8,27,27,8);
                    break;
                case 10:
                    replace_tile_duo(map,11,26,26,11);
                    break;
                case 16:
                    replace_tile_duo(map,12,29,29,12);
                    break;
            }
        }
        map->tiles[map_index(map,x,y)] += tile.rotation * 1000;
    }
}
void replace_tile_duo(map_t *map,int base1, int replace1, int base2, int replace2)
{
    for(int i=0;i<map->width;i++)
    {
        for(int j=0;j<map->height;j++)
        {
            tile_t tile;
            get_tile(&tile,map->tiles[map_index(map,i,j)]);
            if(tile.id == base1)
            {
                map->tiles[map_index(map,i,j)] = replace1+tile.rotation*1000;
            }
            if(tile.id == base2)
            {
                map->tiles[map_index(map,i,j)] = replace2+tile.rotation*1000;
            }
        }
    }
}
void replace_tile(map_t *map,int base, int replace)
{
    replace_tile_duo(map,base,replace,500,500);
}