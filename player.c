#include <ncurses.h>
#include "header_files/ui.h"
#include "header_files/player.h"
#include "header_files/game.h"      //enthält char definitionen
#include "header_files/utils.h"
#include "header_files/maze.h"


int keyCount = 0;                       //global variable for *
bool gameWon = false;
int inputCopy;                          //copy of input that we also know the KeyInput in draw charakter 

bool draw_charakter(Player *player) 
{
    move(player->y, player->x); 
    char current = inch();                              //get prev char at new location of player
    if(is_border_hit(current))
    {
        return false;                                   //true -> borderhit
    }
    else 
    {
        if(current == KEY_CHAR)                         //true -> key collected
        {
            keyCount--;
        }
        if(current == FINISH_CHAR && keyCount == 0) 
        {
            gameWon = true;
        }
        if(current == FINISH_CHAR && keyCount != 0)     //cannot go in Finish while not collected all keys
        {
            int y = player->y;                          //Finish_char got deleted in handle_input so draw it again
            int x = player->x;
            

            switch (inputCopy)                          //reverse input to send player back to old position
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
            move(y,x);      //FEHLER
            set_color(FINISH_COLOR);
            addch(FINISH_CHAR);
            reset_color();
            
        } else                                          //normal movementcase
        {
            set_color(player->color);
            addch(player->symbol);
            reset_color();
        }
        refresh();
        return true;       
    }
}



bool handle_input(Player *player, int input)
{
    inputCopy = input;
    move(player->y, player->x); 
    addch(' ');                     //delete playerchar at old position

    if(is_valid_move(input))        //validcheck nicht mehr in der main also nicht löschen Johannes!!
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

    bool isBorderHit =  !draw_charakter(player);
    return isBorderHit;
}

