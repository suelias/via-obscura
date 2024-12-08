#include <ncurses.h>
#include "header_files/utils.h"
#include "header_files/ui.h"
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
void get_highscore_path(int ycurservalue, char* path)
{
    if(ycurservalue == (int)(get_terminal_size_y_center()))
    {
        strcpy(path, "highscore1.txt");
    }else if(ycurservalue == (int)(get_terminal_size_y_center())+2)
    {
        strcpy(path,"highscore2.txt");
    }else
    {
        strcpy(path,"highscore3.txt");
    }
}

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

int currenttime;
bool add_highscore(int score,char* highscorefilename)
{
    FILE* fp = fopen(highscorefilename,"r");
    int current_highscore = 1e9;
    bool newhighscore = false;
    currenttime = score;
    if(fp != NULL)
    {
        if(fscanf(fp,"%d", &current_highscore) != 1)
        {
            current_highscore = 1e9;
        }
        fclose(fp);
    }

    if(score < current_highscore)
    {
        fp = fopen(highscorefilename, "w");
        if(fp != NULL)
        {
            fprintf(fp, "%d", score);
            fclose(fp);
            newhighscore = true;
            //return;
        }else
        {
            perror("Could not open file");
        }   
    }    
    return newhighscore;
}

void display_highscore(bool newhighscore, bool isWin, char* highscorefilename)
{
    FILE* fp = fopen(highscorefilename,"r");
    if(fp == NULL)
    {
        perror("Could not open file");
        return;
    }
    int highscoresek;
    if(fscanf(fp,"%d", &highscoresek) != 1)
    {
        highscoresek = -1;
    }
    if(newhighscore)
    {
        set_Color(COLOR_RED);
        mvprintw(1,1,"new Highscore: %02d:%02d", (int)highscoresek/60,highscoresek%60);
        reset_Color();
    } else
    {
        mvprintw(1,1,"Highscore: %02d:%02d", (int)highscoresek/60,highscoresek%60);
    }
    if(isWin)
    {
        mvprintw(2,1,"your time: %02d:%02d", (int)currenttime/60,currenttime%60);
    }
    fclose(fp);
    refresh();
}

//time bums----------------
time_t starttime;
time_t now;
//int countfordebugging = 0;

void init_time()
{
    starttime = time(NULL);
}

void print_time()
{
    now = time(NULL);
    int diff = now - starttime;
    int min = (int)(diff/60);
    int sek = diff % 60;
    //countfordebugging++;        
    mvprintw(1,1,"%02d:%02d",min,sek);
    refresh();
}

int get_time()
{
    return time(NULL)-starttime;
}



