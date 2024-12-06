#include <ncurses.h>
#include "header_files/ui.h"
#include "header_files/player.h"
#include "header_files/game.h"      //enthält char definitionen
#include "header_files/utils.h"
#include "header_files/maze.h"

int keyCount =0;
bool gameWon = false;
int inputCopy;

bool draw_Charakter(Player *player) 
{
    move(player->y, player->x); 
    char current = inch();              //get prev char at new location of player
    if(current == BORDER_CHAR)
    {
        return true;                    //true -> borderhit
    }
    else 
    {
        if(current == KEY_CHAR)              //true -> key collected
        {
            keyCount--;
        }
        if(current == FINISH_CHAR && keyCount == 0)
        {
            gameWon = true;
        }
        if(current == FINISH_CHAR && keyCount != 0)
        {
            int y = player->y;
            int x = player->x;

            switch (inputCopy)
            {
            case KEY_UP:
                inputCopy = KEY_DOWN;
                break;
            case KEY_DOWN:
                inputCopy = KEY_UP;
                break;
                case KEY_LEFT:
                inputCopy = KEY_RIGHT;
                break;
                case KEY_RIGHT:
                inputCopy = KEY_LEFT;
                break;
            default:
                break;
            }
            handle_input(player, inputCopy);
            move(y,x);
            set_Color(FINISH_COLOR);
            addch(FINISH_CHAR);
            reset_Color();
        } else
        {
            set_Color(player->color);
            addch(player->symbol);
            reset_Color();
        }
        
        refresh();
       
        return false;
    }
}



bool handle_input(Player *player, int input)
{
    inputCopy = input;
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

