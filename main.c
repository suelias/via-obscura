//----------------------LIBRARYS---------------------------------------

#include <stdio.h>
#include <ncurses.h>                            //used for interface interaction and input
                                                //include interface of main-functions
#include <stdlib.h>                             // standard C-bib
#include <signal.h>
#include <string.h>                             //manupulation of chars and strings

#include <unistd.h>                             //sleep for elias thanks nur vorrübergehend!

//------------------------HEADER-----------------------------------------

#include "header_files/main.h"


//----------------------- MAIN ------------------------------------------
int main()
{
    char* levelname = "lev2.txt";
    int playerX, playerY; 
    int inputkey;

    int ihateJohannes = 0;
    if(ihateJohannes == 1)
    {
         
        Player player = {playerX, playerY, '@'};

        printf("i like switsches");                 //i dont know  its a no brainer 
        gameSetup();                                //starts game        
        printStartScreen();                         //prints startscreen
        sleep(5);
        drawGame(&playerX, &playerY,"lev2.txt");      //adress of starting positon is handed over to drawGame() as two pointer (and doc name of lev)
        drawCharakter(&player);           //draw charakter at top left free spot
        sleep(5);
        gameEnd();                                  //ends game
        return 0;
    }

    Player player = {playerX, playerY, '@'};
    
    gameSetup();
    drawGame(&playerX,&playerY,levelname);
    drawCharakter(&player);
    bool running = true;

    while(running)
    {
        inputkey = getch();
        if(inputkey != ERR)
        {
            switch(inputkey)
            {
            case KEY_ENTER:
                running = false;
                break;
            case KEY_UP:
                handle_input(&player, inputkey);
                break;
            case KEY_DOWN:
                handle_input(&player, inputkey);
                break;  
            case KEY_LEFT:
                handle_input(&player, inputkey);
                break;  
            case KEY_RIGHT:
                handle_input(&player, inputkey);
                break;    
            default:
                break;
            }
        }
        usleep(100000);
    }

    gameEnd();
    return 0;
}


