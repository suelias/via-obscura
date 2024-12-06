#include <ncurses.h>
#include "header_files/ui.h"
#include "header_files/player.h"
#include "header_files/utils.h"
#include "header_files/maze.h"

int keyCount =0;


bool draw_Charakter(Player *player) 
{
    move(player->y, player->x); 
    char current = inch();              //get prev char at new location of player
    if(current == '#')
    {
        return true;                    //true -> borderhit
    }
    else 
    {
        if(current == '*')              //true -> key collected
        {
            keyCount--;
        }
        set_Color(player->color);
        addch(player->symbol);
        reset_Color();
        refresh();
       
        return false;
    }
}

bool handle_input(Player *player, int input)
{
    move(player->y, player->x); 
    addch(' ');

    if(is_valid_move(input))    //validcheck nicht mehr in der main also nicht löschen Johannes!!
    {
        switch (input)
        {
        case KEY_UP:
            player->y--; 
            break;
        case KEY_DOWN:
            player->y++; 
            break;
        case KEY_LEFT:
            player->x--; 
            break;
        case KEY_RIGHT:
            player->x++; 
            break;
        default:
            break;
        }
    }
    bool i =  draw_Charakter(player);
    return i;
}

