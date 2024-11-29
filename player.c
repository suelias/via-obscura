#include <ncurses.h>
#include "../header_files/player.h"

void drawCharakter(int x, int y, char symbol) {
    move(x, y);
    addch(symbol);
    refresh();
}