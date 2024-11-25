#include <stdio.h>
#include <ncurses.h> //used for interface interaction and input
#include "main.h" //include interface of main-functions
#include <stdlib.h> // standard C-bib
#include <signal.h>
#include <string.h>//manupulation of chars and strings

#define BARRIER '#'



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


//----------------------paint Gamefield-----------------------------------------------------



void paint() {
    clear(); // clear the screen

    // Example map
    char *map[] = {
        "   ####   ",
        "   ####   ",
        "   #  #   ",
        "   #  #   ",
        "####  ####",
        "#  #  #  #",
        "##########"
    };

    int rows = sizeof(map) / sizeof(map[0]);
    int cols = strlen(map[0]);

    for (int i = 0; i < rows; i++) {
        mvprintw(i, 0, "%s", map[i]);
    }

    refresh(); // refresh the screen to show changes
}

//-----------------------------------------------------------------------