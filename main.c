//----------------------LIBRARYS---------------------------------------

#include <ncurses.h>                                                                  
#include <unistd.h>      
#include <stdio.h>                       

//------------------------HEADER-----------------------------------------

#include "header_files/main.h" 

//----------------------- MAIN ------------------------------------------

int main()
{
    game_setup();
    bool gameRunning = true;
    bool showStart = true;
    Player player = {0, 0, '@', COLOR_GREEN}; 
    Keys keys = {keyCount, COLOR_YELLOW};
    int inputKey;                                   
    char highscorefile[20];                       
    char levelName[20];                             //stores level path
    int levelAmount = 3;

    while(gameRunning)
    {
        //------------- Startscreen ------------
        
        if(showStart)                               //skip show startscreen if we want to replay level
        {   
            print_start_screen(levelAmount);
            int selectedLevel;

            while(true)                             //startscreen keycheck loop
            {
                inputKey = getch();
                if(inputKey != ERR)
                {
                    selectedLevel = update_start_screen(inputKey, levelAmount);
                }
                if (inputKey == '\n')
                {
                    break;
                }
                usleep((int)10000);                 //just for performance that the cpu gets some vacation
            }                 
            get_level_path(selectedLevel, levelName, highscorefile);
        }

        //----------- Gamescreen ----------------

        bool newHighscore = false;
        draw_map(&player.x,&player.y,levelName);   
        draw_charakter(&player);
        
        if(!error_check(levelName))                 //checks if terminal is big enough to print map
        {
            break;
        }


        bool isBorderHit = false;
        init_time();

        while(!gameWon)                             //gamescreen keycheckup loop
        {
            print_time();

            inputKey = getch();         

            if(inputKey != ERR)
            {
                isBorderHit = handle_input(&player, inputKey); 
                if(isBorderHit)
                {
                    break;
                }
            }
           
            usleep((int)10000);                     //just for performance
        }
        if(gameWon)                                
        {
            newHighscore = add_highscore(get_time(),highscorefile);
        }

        //------------- EndScreen ------------

        print_end_screen(gameWon);
        display_highscore(newHighscore, gameWon, highscorefile);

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


