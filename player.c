#include <ncurses.h>
#include "header_files/player.h"
#include "header_files/utils.h"

void drawCharakter(Player *player) {
    move(player->x, player->y);
    addch(player->symbol);
    refresh();
}

void handle_input(Player *player,char move)
{
    move(player->x, player->y);
    addch(' ');
    
    if(is_valid_move(move))
    {
        switch (move)
        {
        case 'u':
            player->x++;
            break;
        case 'd':
            player->x--;
            break;
        case 'r':
            player->y++;
            break;
        case 'l':
            player->y--;
            break;
        default:
            break;
        }
    }
}

