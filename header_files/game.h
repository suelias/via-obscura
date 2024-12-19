#ifndef GAME_H
#define GAME_H

#define START_POSITION_CHAR 's'
#define FINISH_CHAR '0'

#define KEY_CHAR '*'
#define FINISH_COLOR COLOR_RED
#define KEY_COLOR COLOR_YELLOW

typedef struct 
{
    int count;
    short color;
}Keys;

void game_setup(); 
void game_end(); 
void draw_Game(int *startX, int *startY, char* levname); /

#endif // GAME_H