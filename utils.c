#include <ncurses.h>
#include "header_files/utils.h"
#include <time.h>

clock_t start_time = 0;
double elapsed_time = 0.0;
static int clock_running = 0;

int get_Terminal_Size_x(void) {
    return getmaxx(stdscr);     
}

int get_Terminal_Size_y(void) {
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

void start_timer()
{
    if(!clock_running)
    {
        start_time = clock();
        clock_running = 1;
    }
}

int stop_timer()
{
    if(clock_running)
    {
        clock_t stop_time = clock();
        elapsed_time += ((double)(stop_time - start_time) )/CLOCKS_PER_SEC;
        clock_running = 0;
    }
    return elapsed_time;

}

/*
double get_elapsed_time()
{

}

*/
