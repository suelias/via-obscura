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
    char highscorePath[30];                       
    char levelPath[30];                             
    int levelAmount = 3;

    

    while(gameRunning)
    {
        //------------- Startscreen ------------
        if(showStart)                               //skip startscreen if replay level
        {   
            if(!check_start_size(levelAmount))
            {
                return 0;
            }
            print_start_screen(levelAmount);
            int selectedLevel;

            while(true)                             //startscreen keycheck loop
            {
                inputKey = getch();
                if(inputKey != ERR)
                {
                    selectedLevel = update_start_screen(inputKey, levelAmount);
                }
                if(inputKey == '\n')
                {
                    break;
                }

                if(esc_game(inputKey))
                {        
                    return 0;
                }

                usleep((int)10000);                 
            }                 
            get_level_path(selectedLevel, levelPath, highscorePath);
        }

        //----------- Gamescreen ----------------

        bool newHighscore = false;
        draw_map(&player.x,&player.y,levelPath);   
        draw_charakter(&player);
        
        if(!error_check(levelPath))                 //check terminal = big enough?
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

                if(esc_game(inputKey))
                {        
                    return 0;
                }
            }
           
            usleep((int)10000);                     
        }
        if(gameWon)                                
        {
            newHighscore = add_highscore(get_time(),highscorePath);
        }

        //------------- EndScreen ------------

        print_end_screen(gameWon);
        display_highscore(newHighscore, gameWon, highscorePath);

        usleep((int)1000000);                           //dump-user-protection

        gameWon = false;                            
        showStart = true;

        bool selectionMade = false;
        while (!selectionMade)
        {
            inputKey = getch();
            if(inputKey!= ERR)
            {
                selectionMade = handle_end_user_input(inputKey, &showStart, &gameRunning);
                
                if(esc_game(inputKey))
                {        
                    return 0;
                }
            }
            usleep((int)10000);                     
        }
    }
    game_end();         
    return 0;
}


