#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include "header_files/game.h"
#include "header_files/maze.h"
#include "header_files/utils.h"
#include "header_files/ui.h"
#include "header_files/player.h"

void game_Setup() 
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

void game_End() 
{
    nocbreak();                         // Return to normal line buffering
    echo();                             // Echo pressed keys to the screen
    keypad(stdscr, 0);                  // Disable reading of function keys
    timeout(-1);                        // Make getch() blocking again
    curs_set(1);                        // Show the default screen cursor
    endwin();                           // End ncurses mode
}

void draw_Game(int *startX, int *startY, char* levname) 
{
    clear();
    keyCount = 0;
    /*
    char filepath[256];
    snprintf(filepath, sizeof(filepath), "../LevelFiles/%s", levname);
    */

    FILE* fp = fopen(levname, "r");     //open file and READ ("r")

    if(fp == NULL)                      //Errorcheck
    {                    
        mvprintw(0, 0, "Error: Could not open file %s", levname);
        refresh();
        return;
    }
                                        
    int mapsizex = get_Map_Size_x(levname);    //get sizes
    int mapsizey = get_Map_Size_y(levname);
    int terminalsizex = get_terminal_size_x_center();
    int terminalsizey = get_terminal_size_y_center();

    if(mapsizex == -1 || mapsizey == -1)    //Errorcheck
    {
        mvprintw(0,0,"Error: Could not get map size");
        refresh();
        fclose(fp);
        return;
    }


    char current;
    int row = (int)((terminalsizey)-mapsizey/2);    //startvalues to CENTER map
    int column = (int)((terminalsizex)-mapsizex/2); 
    bool foundStart = false; 
    

    while ((current = fgetc(fp)) != EOF) 
    {

        if(current == '\n') 
        {                           
            row++;
            column = (int)((terminalsizex)-mapsizex/2);   //column set to startvalue after \n
        } else 
        {
            
            if(!foundStart && current == START_POSITION_CHAR)
            {
                *startX = column;   //if startposition found: set player coords
                *startY = row;
                foundStart = true;  
            } 

            mvprintw(row, column++, "%c", current); 

            if(current == KEY_CHAR)
            {
                keyCount++;
                set_Color(KEY_COLOR);
                move(row, column-1);
                addch(current);
                reset_Color();
            }
            if(current == FINISH_CHAR)    
            {
                set_Color(FINISH_COLOR);
                move(row, column-1);
                addch(current);
                reset_Color();
            }
               
        }
    }
    fclose(fp);
    refresh();
}