#include <ncurses.h>
#include "header_files/utils.h"

int getTerminalSizex(void) {
    return getmaxx(stdscr);     
}

int getTerminalSizey(void) {
   return getmaxy(stdscr);     
}

int is_valid_move(char input)
{
    switch (input)
    {
    case 'u':
        return 1;
        break;
    case 'd':
        return 1;
    case 'l':
        return 1;
    case 'r':
        return 1;
    default:
        return 0;
        break;
    }
}