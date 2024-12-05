#include <ncurses.h>
#include "header_files/ui.h"
#include "header_files/player.h"
#include "header_files/utils.h"
#include "header_files/maze.h"

int drawCharakter(Player *player) {
    move(player->y, player->x); 
    char c = inch();
    if(c == '#')
    {
        return 1;
    }
    else
    {
        setColor(player->color);
        addch(player->symbol);
        resetColor();
        refresh();
        return 0;
    }
   
}

int handle_input(Player *player, int input)
{
    
    move(player->y, player->x); 
    addch(' ');

    if(is_valid_move(input))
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
    int i =  drawCharakter(player);
    return i;
}

void init_player(Player *player, char* levelname)
{
    FILE* fp = fopen(levelname, "r");

    if(fp == NULL) {
        mvprintw(0, 0, "Error: Could not open file %s", levelname);
        refresh();
        return;
    }
    
    char currentchar;
    int mapsizex = getMapSizex(levelname);
    int mapsizey = getMapSizey(levelname);
    int terminalsizex = getTerminalSizex();
    int terminalsizey = getTerminalSizey();
    int z = (int)((terminalsizey/2)-mapsizey/2);
    int s = (int)((terminalsizex/2)-mapsizex/2);

    while ((currentchar = fgetc(fp)) != EOF)
    {
        if(currentchar != 's' && currentchar != '\n')
        {
            s++;
        }else if(currentchar != 's' && currentchar == '\n')
        {
            z++;
            s = (int)((terminalsizex/2)-mapsizex/2);
        } else if (currentchar == 's')
        {
            player->x = s;
            player->y = z;
        }
    }
}
