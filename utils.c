#include <ncurses.h>
#include "header_files/utils.h"
#include <time.h>
#include <unistd.h>
#include <string.h>

int get_terminal_size_x(void) 
{
    return getmaxx(stdscr);     
}

int get_terminal_size_x_center(void)
{
    return (int)getmaxx(stdscr)/2; 
}

int get_terminal_size_y(void) 
{
   return getmaxy(stdscr);     
}

int get_terminal_size_y_center(void) 
{
   return (int)getmaxy(stdscr)/2;     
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

void get_level_path(int ycurservalue, char* path)
{
    

    if(ycurservalue == (int)(get_terminal_size_y_center()))
    {
        strcpy(path, "lev1.txt");
    }else if(ycurservalue == (int)(get_terminal_size_y_center())+2)
    {
        strcpy(path,"lev2.txt");
    }else
    {
        strcpy(path,"lev3.txt");
    }
    
    
}

/*inputKey = getch();
            if(inputKey!= ERR)
            {
                switch (inputKey)
                {
                case '\n':
                    showStart = false;
                    selectionMade = true;
                    break;
                case 27:
                    gameRunning = false;
                    selectionMade = true;
                    break;
                default:
                    selectionMade = true;
                    break;
                }
            }*/

bool handle_end_user_input(int keyInput, bool* showStart, bool* gameRunning)
{
    switch (keyInput)
    {
        case '\n':
            *showStart = false;
            return true;
            break;
        case 27:
            *gameRunning = false;
            return true;
            break;
        default:
            return true;
            break;
    }
}




 clock_t start_time = 0;

long get_Clock()
{
    clock_t start = clock();
    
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

void add_highscore(double score)
{
    FILE* fp = fopen("highscore.txt","r");
    double current_highscore = 1e9;
    
    if(fp != NULL)
    {
        if(fscanf(fp,"Time %lf seconds", &current_highscore) != 1)
        {
            current_highscore = 1e9;
        }
        fclose(fp);
    }

    if(score < current_highscore)
    {
        fp = fopen("highscore.txt", "w");
        if(fp == NULL)
        {
            perror("Could not open file");
            return;
        }
        fprintf(fp, "Time %.2f seconds\n", score);
        fclose(fp);
    }

    

}

void display_highscore()
{
    FILE* fp = fopen("highscore.txt","r");
    if(fp == NULL)
    {
        perror("Could not open file");
        return;
    }
    char buffer[256]; // only a temporer variable to store input from data
    int row = 0;
    while(fgets(buffer, sizeof(buffer),fp)!= NULL)
    {
        mvprintw(row++, (get_terminal_size_y()/2), "%s", buffer);
    }
    fclose(fp);
    refresh();
}




