#define _POSIX_C_SOURCE 199309L //mit chat gemacht
#include <ncurses.h>
#include <time.h>
#include "header_files/utils.h"
#include "header_files/ui.h"
#include "header_files/game.h"
#include <string.h>




void get_terminal_size_center(int* x, int* y)
{
    *x = (int)getmaxx(stdscr)/2;
    *y = (int)getmaxy(stdscr)/2;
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

int currenttime;        //wird gebraucht für Kommunikation zwischen display_highscore und add highscore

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

void display_highscore(bool newhighscore, bool isWin, char* highscorefilename) //notiz für John: kannst du nicht so einfach in ui.c packen weil currenttime kommuniziert zwischen beiden :)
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
        set_color(COLOR_RED);
        mvprintw(1,1,"new Highscore: %02d:%02d", (int)highscoresek/60,highscoresek%60);
        reset_color();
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

void get_level_path(int level, char* levelPath, char* highscorePath)
{
    switch (level)
    {
    case 1:
        strcpy(levelPath, LEVEL_1_PATH);
        strcpy(highscorePath, HIGHSCORE_1_PATH);
        break;
    case 2:
        strcpy(levelPath, LEVEL_2_PATH);
        strcpy(highscorePath, HIGHSCORE_2_PATH);
        break;
    case 3:
        strcpy(levelPath, LEVEL_3_PATH);
        strcpy(highscorePath, HIGHSCORE_3_PATH);
        break;
    default:
        strcpy(levelPath, "ERROR no such lev");
        strcpy(highscorePath, "ERROR no such lev");
        break;
    }
}

//------- time ---- mit chat gemacht

struct timespec start, end;


void init_time()
{
    clock_gettime(CLOCK_MONOTONIC, &start);
}

void print_time()
{
    clock_gettime(CLOCK_MONOTONIC, &end);

    long seconds = end.tv_sec - start.tv_sec;
    long nanoseconds = end.tv_nsec - start.tv_nsec;
    double elapsed = seconds + nanoseconds * 1e-9;
    
    int min = (int)(elapsed/60);
    int sek = (int)elapsed % 60;
    
    mvprintw(1,1,"%02d:%02d",min,sek);
    refresh();
}

int get_time()
{
    long seconds = end.tv_sec - start.tv_sec;
    return ((int)seconds);
}

//-----------------

bool is_border_hit(char* current)
{
    if(*current == BORDER_CHAR)
    {
        return true;
    }
    return false;
}

bool esc_game(int inputKey)
{
    if(inputKey == KEY_END)
    {
        game_end();  
        return true;       
    }
    return false;
}



