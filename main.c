#include <stdio.h>
#include <ncurses.h> //used for interface interaction and input
#include "main.h" //include interface of main-functions
#include <stdlib.h> // standard C-bib
#include <signal.h>
#include <string.h>//manupulation of chars and strings


#include <unistd.h> //sleep for elias thanks nur vorrübergehend!


//----------------------- MAIN ------------------------------------------
int main()
{
    printf("HI");
    gameSetup();
    drawGame();
    sleep(5);
    gameEnd();
    return 0;
}


