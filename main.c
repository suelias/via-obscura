//----------------------LIBRARYS---------------------------------------

#include <ncurses.h>                                                                  
#include <unistd.h>                             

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
    int inputKey;                                   //stores pressed key info
    char highscorefile[20];                         //stores highscore filepath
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

        bool newhighscore = false;
        draw_map(&player.x,&player.y,levelName);   
        draw_charakter(&player);
        
        if(!error_check(levelName))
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


