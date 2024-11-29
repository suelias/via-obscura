#include <ncurses.h>
#include "header_files/ui.h"
#include "header_files/player.h"
#include "header_files/utils.h"

void drawCharakter(Player *player) {
    move(player->y, player->x); 
    setColor(player->color);
    addch(player->symbol);
    resetColor();
    refresh();
}

void handle_input(Player *player, int input)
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
    drawCharakter(player);
}
