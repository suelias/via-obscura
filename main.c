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
    
    int y1 = print_Start_Screen();
    y1 = start_input(y1, KEY_UP);
    y1 = start_input(y1, KEY_DOWN);

    while(true)
    {
        int keyInput = getch();
        if(keyInput != ERR)
        {
            y1 = start_input(y1, keyInput);
        }
        if (keyInput == '\n')
        {
            break;
        }
    }

    char* levelname;               //stores level path

    if(y1 == (int)(get_Terminal_Size_y()/2))
    {
        levelname = "lev1.txt";
    }else if(y1 == (int)(get_Terminal_Size_y()/2)+2)
    {
        levelname = "lev2.txt";
    }else
    {
        levelname = "lev3.txt";
    }



    
    int inputKey;                               //stores pressed key info
    Player player = {0, 0, '@', COLOR_GREEN}; 
    Keys keys = {keyCount, COLOR_YELLOW};
    bool all_keys_collected = false;

 

    //----------------------------

    game_Setup();
    draw_Game(&player.x,&player.y,levelname);
    draw_Charakter(&player);
    
    //----------------------------

    
    int test;  
    test = start_timer();
    

    bool isBorderHit = false;

    

    while(!gameWon)
    {
        inputKey = getch();         //getch ncurses-function -> get keyinput
        
        mvprintw(5, 5, "%d", keyCount); //just for debugging

        double seconds = timer(test);
        mvprintw(1,1,"%f",seconds);
        
     

        if(inputKey != ERR)
        {
            isBorderHit = handle_input(&player, inputKey); 
        }

        if(isBorderHit)
        {
            break;
        }

        if(keys.count == 0)
        {
            all_keys_collected = true;
        }
       
        usleep(10000);              //just for performance that the cpu gets some vacation
    }

   
  
 

            //alles ab hier noch entwicklungsland
    int noneed; 
    set_Color(COLOR_YELLOW);
    draw_Game(&noneed,&noneed,"gameover.txt");
    reset_Color();
    print_At_Hight("presse <ENTER> to restart",3*(int)get_Terminal_Size_y()/4,-1,1);
    sleep(5);
    game_End();         
    return 0;
    
}


