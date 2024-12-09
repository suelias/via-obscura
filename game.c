#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include "header_files/game.h"
#include "header_files/maze.h"
#include "header_files/utils.h"
#include "header_files/ui.h"
#include "header_files/player.h"

void game_setup() 
{
    initscr();                          // Initialize the ncurses screen
    cbreak();                           // Disable line buffering, pass on everything to the program
    noecho();                           // Don't echo pressed keys to the screen
    keypad(stdscr, 1);                  // Enable reading of function keys like F1, F2, arrow keys, etc.
    curs_set(0);                        // Hide the default screen cursor
    start_color();                      // Enable color functionality
    nodelay(stdscr, TRUE);              // Make getch() non-blocking
    keypad(stdscr, TRUE);               // Enable keypad input for the standard screen
}

void game_end() 
{
    nocbreak();                         // Return to normal line buffering
    echo();                             // Echo pressed keys to the screen
    keypad(stdscr, 0);                  // Disable reading of function keys
    timeout(-1);                        // Make getch() blocking again
    curs_set(1);                        // Show the default screen cursor
    endwin();                           // End ncurses mode
}

