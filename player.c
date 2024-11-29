#include <ncurses.h>
#include "header_files/player.h"
#include "header_files/utils.h"

void drawCharakter(Player *player) {
    move(player->x, player->y);
    addch(player->symbol);
    refresh();
}

void handle_input(Player *player,short move)
{
    move(player->x, player->y);
    addch(' ');
    
    if(is_valid_move(move))
    {
        switch (move)
        {
        case KEY_UP:
            player->x++;
            break;
        case KEY_DOWN:
            player->x--;
            break;
        case KEY_RIGHT:
            player->y++;
            break;
        case KEY_LEFT:
            player->y--;
            break;
        default:
            break;
        }
    }
}

