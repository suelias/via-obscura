#include <ncurses.h>
#include "../header_files/utils.h"

int getTerminalSizex(void) {
    return getmaxx(stdscr);     
}

int getTerminalSizey(void) {
   return getmaxy(stdscr);     
}