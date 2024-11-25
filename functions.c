#include <stdio.h>
#include <ncurses.h>                    //used for interface interaction and input
#include "main.h"                       //include interface of main-functions
#include <stdlib.h>                     // standard C-bib
#include <signal.h>
#include <string.h>                     //manupulation of chars and strings





//---------------------------Game Setup (and close)------------------------------
/*
Es fehlt noch die ermittlung der 
windowgröße umd das "Spielfeld" daran anzupassen.
fraglich inwieweit umsetzbar weil map ja durch die 
spielfeldgröße vorgegeben ist und nicht 
durch die windowgröße.
*/

void gameSetup()
{
    initscr();                          //starts ncruses-Mode
    cbreak();                           //schaltet zeilenpuffer aus
    noecho();                           //kein visuelles Feedback auf tastaturinput
    keypad(stdscr, 1);                  //stdscr ist das Window (bei uns standartscreen) auf true gestezt für keypad also keys können im standart screen eingelesen werden
    timeout(100000);                    //timeout für eingabe. in ms
    curs_set(0);                        //curser wird auf null gesetzt 
    drawGame();
}
void gameEnd() {
    nocbreak();                         // re-enable line buffering
    echo();                             // re-enable echo
    keypad(stdscr, FALSE);              // disable keypad input for stdscr
    timeout(-1);                        // disable input timeout
    curs_set(1);                        // show cursor
    endwin();                           // ends ncurses mode
}


//----------------------paint Gamefield-----------------------------------------------------



void drawGame() {
    clear();                            //clear the screen

    FILE* fp = fopen("lev1.txt", "r");  //open file

    if(fp == NULL)                      //check if open file was a succsess
    {
        mvprintw(0,0,"Error");          //print at top left cornor "Error" (mvprintw explained a few lines down)
        refresh();                      //refresh to show changes
        return;                         //end
    }   



    char c;                             //the current char
    int z = 0;                          //zeilen counter
    int s = 0;                          //spalten counter


    while ((c = fgetc(fp))!=EOF)        //do it as long as u get chars 
    {                                   //c=fgetc(fp) because every time u do fgetc(fp) the next time u get the next char
                                        //so we just change the char to the next at the beginn of the procedure
        if(c == '\n')                   //if Zeilenumbruch then no print just z +1 and s back to zero
        {
            z++;
            s=0;
            
        }else                           //mvprintw is a print method of ncurses the u can print at a curse position (for example position (0,0) is the top left corner)
        {
            mvprintw(z,s++,"%c",c);     //if no Zeilenumbruch then print at curser position z, s (s+1 after the print) %c and the char for that is c
        }
    }
    fclose(fp);                         //close doc 
    refresh();                          //refresh the screen to show changes
}

//-----------------------------------------------------------------------