#include <ncurses.h>
#include "header_files/utils.h"

int getTerminalSizex(void) {
    return getmaxx(stdscr);     
}

int getTerminalSizey(void) {
   return getmaxy(stdscr);     
}

int is_valid_move(int input)
{
    switch (input)
    {
    case KEY_UP:
        return 1;
        break;
    case KEY_DOWN:
        return 1;
        break;
    case KEY_RIGHT:
        return 1;
        break;
    case KEY_LEFT:
        return 1;
        break;
    default:
        return 0;
        break;
    }
}