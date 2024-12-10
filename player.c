#include <ncurses.h>
#include "header_files/ui.h"
#include "header_files/player.h"
#include "header_files/game.h"      //enthält char definitionen
#include "header_files/utils.h"
#include "header_files/maze.h"


int keyCount = 0;                       //global variable for *
bool gameWon = false;                   //also global variable
int inputCopy;                          //copy of input that we also know the KeyInput in draw charakter 

bool draw_charakter(Player *player) 
{
    move(player->y, player->x); 
    char current = inch();                              //get prev char at new location of player
    
    if(is_border_hit(&current))
    {
        return false;                                   //true -> borderhit
    }
    else if(new_player_location_check(player, &current))     //does player try to go in finish while not collected all keys?
    {
        set_color(player->color);
        addch(player->symbol);
        reset_color();
    }
    refresh();
    return true;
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

void key_check(char* charToCheck)
{
    if(*charToCheck == KEY_CHAR)                         //true -> key collected
        {
            keyCount--;
        }
}

void game_won_check(char* charToCheck)
{
    if(*charToCheck == FINISH_CHAR && keyCount == 0) 
        {
            gameWon = true;
        }
}

void set_player_back(Player* player)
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
            move(y,x);      
            set_color(FINISH_COLOR);
            addch(FINISH_CHAR);
            reset_color();
}

bool new_player_location_check(Player* player, char* current)
{
    key_check(current);                              //keyCount update
    game_won_check(current);

    if(*current == FINISH_CHAR && keyCount != 0)     //does player try to go in finish while not collected all keys?
    {
        set_player_back(player);
        return false;
    }else
    {
        return true;
    }
    
}