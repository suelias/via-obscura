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
    char* levelname;

    int ihateJohannes = 1;
    if(ihateJohannes == 1)
    {
        int startX, startY;  
        Player player = {startX, startY, '@'};

        printf("i like switsches");                 //i dont know  its a no brainer 
        gameSetup();                                //starts game

                              
        printStartScreen();                         //prints startscreen
        sleep(5);
        drawGame(&startX, &startY,"lev2.txt");      //adress of starting positon is handed over to drawGame() as two pointer (and doc name of lev)
        drawCharakter(startX,startY,'@');           //draw charakter at top left free spot
        sleep(5);
        gameEnd();                                  //ends game
        return 0;
    }

    int playerX, playerY;
    gameSetup();
    drawGame(&playerX,&playerY,levelname);


}


