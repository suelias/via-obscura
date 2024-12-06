#include <ncurses.h>
#include "header_files/utils.h"
#include <time.h>
#include <unistd.h>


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

clock_t start_time = 0;

long get_Clock()
{
    clock_t start = clock();
    sleep(1);
    return (long)(clock()-start);
}



int start_timer()
{
    start_time = clock();
    return clock();

}

int timer(int timestart)
{
    clock_t elapsed_time = clock() - start_time;

    double seconds = (double)(elapsed_time*100 /CLOCKS_PER_SEC);
    
    return seconds;
}

void timer2(long clockspeed, int* mil, int *sec,int  *min)
{
    clock_t elapsed_time = clock() - start_time;

     *sec = (int)(elapsed_time /clockspeed);
     *mil = (int)(elapsed_time/clockspeed);
     *min = (int)((elapsed_time/clockspeed)/60);
}




