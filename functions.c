#include <stdio.h>
#include <ncurses.h> //used for interface interaction and input
#include "main.h" //include interface of main-functions
#include <stdlib.h> // standard C-bib
#include <signal.h>
#include <string.h>//manupulation of chars and strings


//---------------------------Game Setup (and close)------------------------------
void gameSetup()
{
    initscr();  //starts ncruses-Mode
    cbreak();   //schaltet zeilenpuffer aus
    noecho();   //kein visuelles Feedback auf tastaturinput
    keypad(stdscr, 1); //stdscr ist das Window (bei uns standartscreen) auf true gestezt für keypad also keys können im standart screen eingelesen werden
    timeout(100000); //timeout für eingabe. in ms
    curs_set(0); //curser wird auf null gesetzt 
}
void gameEnd() {
    nocbreak(); // re-enable line buffering
    echo();     // re-enable echo
    keypad(stdscr, FALSE); // disable keypad input for stdscr
    timeout(-1); // disable input timeout
    curs_set(1); // show cursor
    endwin();    // ends ncurses mode
}

//-------------------------------------------------------------------------------