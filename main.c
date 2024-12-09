//----------------------LIBRARYS---------------------------------------

#include <stdio.h>
#include <ncurses.h>                            //used for interface interaction and input
                                                //include interface of main-functions
#include <stdlib.h>                             // standard C-bib
#include <signal.h>
#include <string.h>                             //manupulation of chars and strings

#include <unistd.h>                             //sleep 

//------------------------HEADER-----------------------------------------

#include "header_files/main.h" //"test Kommentar"
#include<time.h>

//----------------------- MAIN ------------------------------------------

int main()
{
    game_Setup();
    bool gameRunning = true;
    bool showStart = true;
    Player player = {0, 0, '@', COLOR_GREEN}; 
    Keys keys = {keyCount, COLOR_YELLOW};
    int inputKey;                                   //stores pressed key info
    char highscorefile[20];


    while(gameRunning)
    {
        //------------- Startscreen ------------
        char levelName[20];                         //stores level path

        if(showStart)                               //dont show startscreen if we want to replay level
        {   
            usleep((int)1000);
            int y1 = print_Start_Screen();

            while(true)                             //startscreen keycheck loop
            {
                inputKey = getch();
                if(inputKey != ERR)
                {
                    y1 = start_input(y1, inputKey);
                }
                if (inputKey == '\n')
                {
                    break;
                }
                usleep((int)10000);                 //just for performance that the cpu gets some vacation
            }                 
            get_level_path(y1, levelName);
            get_highscore_path(y1, highscorefile);
        }

        //----------- Gamescreen ----------------
        bool newhighscore = false;
        draw_Game(&player.x,&player.y,levelName);   
        draw_Charakter(&player);
        
        bool isBorderHit = false;
        init_time();
        while(!gameWon)                             //gamescreen keycheckup loop
        {
            print_time();
            //mvprintw(5, 5, "%d", keyCount);       //just for debugging
            inputKey = getch();         

            if(inputKey != ERR)
            {
                isBorderHit = handle_input(&player, inputKey); 
            }
            if(isBorderHit)
            {
                break;
            }
            usleep((int)10000);                     //just for performance
        }
        if(gameWon)
        {
            newhighscore = add_highscore(get_time(),highscorefile);
        }
        //------------- EndScreen ------------
        usleep((int)1000);
        draw_bye_bye_screen(gameWon);
        display_highscore(newhighscore, gameWon, highscorefile);
        gameWon = false;                            
        showStart = true;

        bool selectionMade = false;
        while (!selectionMade)
        {
            inputKey = getch();
            if(inputKey!= ERR)
            {
                selectionMade = handle_end_user_input(inputKey, &showStart, &gameRunning);
            }
            usleep((int)10000);                     //just for performance
        }
    }
    game_End();         
    return 0;
}


