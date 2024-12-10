//----------------------LIBRARYS---------------------------------------

#include <stdio.h>
#include <ncurses.h>                            //used for interface interaction and input
                                                //include interface of main-functions
#include <stdlib.h>                             // standard C-bib
#include <signal.h>
#include <string.h>                             //manupulation of chars and strings

#include <unistd.h>                             //sleep 

//------------------------HEADER-----------------------------------------

#include "header_files/main.h" 
#include<time.h>

//----------------------- MAIN ------------------------------------------

int main()
{
    game_setup();
    bool gameRunning = true;
    bool showStart = true;
    Player player = {0, 0, '@', COLOR_GREEN}; 
    Keys keys = {keyCount, COLOR_YELLOW};
    int inputKey;                                   //stores pressed key info
    char highscorefile[20];                         //stores highscore filepath
    char levelName[20];                             //stores level path

    while(gameRunning)
    {
        //------------- Startscreen ------------
        
        if(showStart)                               //skip show startscreen if we want to replay level
        {   
            int selectedLevcoord = print_start_screen();  //selectedLevcoord stores ycoords of yellow arrows on start screen

            while(true)                             //startscreen keycheck loop
            {
                inputKey = getch();
                if(inputKey != ERR)
                {
                    selectedLevcoord = start_input(selectedLevcoord, inputKey); //stores new ycoords of yellow arrows
                }
                if (inputKey == '\n')
                {
                    break;
                }
                usleep((int)10000);                 //just for performance that the cpu gets some vacation
            }                 
            get_level_path(selectedLevcoord, levelName);
            get_highscore_path(selectedLevcoord, highscorefile);
        }

        //----------- Gamescreen ----------------

        bool newhighscore = false;
        draw_map(&player.x,&player.y,levelName);   
        draw_charakter(&player);
        
        bool isBorderHit = false;
        init_time();

        while(!gameWon)                             //gamescreen keycheckup loop
        {
            print_time();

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

        draw_bye_bye_screen(gameWon);
        display_highscore(newhighscore, gameWon, highscorefile);

        usleep((int)1000000);                           //dumpuserprotection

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
    game_end();         
    return 0;
}


