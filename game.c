#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include "header_files/game.h"
#include "header_files/maze.h"
#include "header_files/utils.h"

void game_Setup() {
    initscr();                          //
    cbreak();                           //
    noecho();                           //
    keypad(stdscr, 1);                  //
    curs_set(0);                        // 
    start_color();                      //
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
}

void game_End() {
    nocbreak();                         // 
    echo();                             //
    keypad(stdscr, 0);                  // 
    timeout(-1);                        // 
    curs_set(1);                        // 
    endwin();                           // 
    nodelay(stdscr, FALSE);
    keypad(stdscr, FALSE);
}

void draw_Game(int *startX, int *startY, char* levname) {
    clear();

    //char filepath[256];
    //snprintf(filepath, sizeof(filepath), "../LevelFiles/%s", levname);

    FILE* fp = fopen(levname, "r");
    if(fp == NULL) {
        mvprintw(0, 0, "Error: Could not open file %s", levname);
        refresh();
        return;
    }

    int mapsizex = getMapSizex(levname);
    int mapsizey = getMapSizey(levname);
    int terminalsizex = getTerminalSizex();
    int terminalsizey = getTerminalSizey();

    if(mapsizex == -1 || mapsizey == -1)
    {
        mvprintw(0,0,"Error: Could not get map size");
        refresh();
        fclose(fp);
        return;
    }

    char c;
    int z = (int)((terminalsizey/2)-mapsizey/2);
    int s = (int)((terminalsizex/2)-mapsizex/2);
    int foundStart = 0;

    while ((c = fgetc(fp)) != EOF) {
        if(c == '\n') {
            z++;
            s = (int)((terminalsizex/2)-mapsizex/2);
        } else {
            if(foundStart != 1 && c == ' ') {
                *startX = z;
                *startY = s;
                foundStart = 1;
            }
            mvprintw(z, s++, "%c", c);
        }
    }
    fclose(fp);
    refresh();
}