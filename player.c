#include <ncurses.h>
#include "header_files/player.h"
#include "header_files/utils.h"

void drawCharakter(int x, int y, char symbol) {
    move(x, y);
    addch(symbol);
    refresh();
}

void handle_input(char move)
{
    if(is_valid_move(move))
    {
        switch (move)
        {
        case 'u':
            //move(player.x++,player.y);
            break;
        
        default:
            break;
        }
    }
}

