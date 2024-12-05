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


//----------------------- MAIN ------------------------------------------
int main()
{
    char* levelname = "lev2.txt";
    int playerX, playerY; 
    int inputkey;

  /*  int ihateJohannes = 0;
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
    }*/

    Player player = {playerX, playerY=2, '@', COLOR_GREEN};
    
    gameSetup();
    drawGame(&playerX,&playerY,levelname);
    drawCharakter(&player);
    bool running = true;
    bool check = true;
    int isBorderHit = 0;
    while(running)
    {
        inputkey = getch();
        if(inputkey != ERR && check || inputkey == 27)
        {
            check = false;
            switch(inputkey)
            {
            case 27:                        //escape 
                running = false;
                break;
            case KEY_UP:
            case KEY_DOWN: 
            case KEY_LEFT:  
            case KEY_RIGHT:
                isBorderHit = handle_input(&player, inputkey);
                break;    
            default:
                break;
            }
        } else if(!check)
        {
            check = true;
        }
        usleep(10000);
        if(isBorderHit == 1)
        {
            running = false;
        }
    }
    int noneed;
    setColor(COLOR_YELLOW);
    drawGame(&noneed,&noneed,"gameover.txt");
    resetColor();
    printAtHight("presse <ENTER> to restart",3*(int)getTerminalSizey()/4,-1,1);
    sleep(10);
    gameEnd();
    return 0;
}


