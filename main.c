#include <stdio.h>
#include <ncurses.h>                            //used for interface interaction and input
#include "main.h"                               //include interface of main-functions
#include <stdlib.h>                             // standard C-bib
#include <signal.h>
#include <string.h>                             //manupulation of chars and strings


#include <unistd.h>                             //sleep for elias thanks nur vorrübergehend!


//----------------------- MAIN ------------------------------------------
int main()
{
    printf("HI");
    gameSetup();

    int startX, startY;                         //starting positon of charakter
    drawGame(&startX, &startY,"lev1.txt");      //adress of starting positon is handed over to drawGame() as two pointer (and doc name of lev)
    drawCharakter(startX,startY,'@');           //draw charakter at top left free spot
    sleep(5);
    gameEnd();
    return 0;
}


