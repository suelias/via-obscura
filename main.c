//----------------------LIBRARYS---------------------------------------

#include <stdio.h>
#include <ncurses.h>                            //used for interface interaction and input
                                                //include interface of main-functions
#include <stdlib.h>                             // standard C-bib
#include <signal.h>
#include <string.h>                             //manupulation of chars and strings

#include <unistd.h>                             //sleep for elias thanks nur vorrübergehend!

//------------------------HEADER-----------------------------------------

#include "header_files/main.h" //"test Kommentar"
#include<time.h>

//----------------------- MAIN ------------------------------------------

int main()
{
    char* levelname = "lev1.txt";
    int playerX=0, playerY=0;           //stores startcoordinfos of player
    int inputKey;                       //stores pressed key info
    Player player = {playerX, playerY, '@', COLOR_GREEN}; 
    double time;

    game_Setup();
    draw_Game(&player.x,&player.y,levelname);
    draw_Charakter(&player);
    
    int test;  
    test = start_timer();
    

    bool isBorderHit = false;

    while(true)
    {
        inputKey = getch();         //getch ncurses-function -> get keyinput
        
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

        usleep(10000);              //just for performance that the cpu gets some vacation
    }

   
  
 

    int noneed;                     //alles ab hier noch entwicklungsland
    set_Color(COLOR_YELLOW);
    draw_Game(&noneed,&noneed,"gameover.txt");
    reset_Color();
    print_At_Hight("presse <ENTER> to restart",3*(int)get_Terminal_Size_y()/4,-1,1);
    sleep(5);
    game_End();         
    return 0;
}


