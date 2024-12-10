#ifndef GAME_H
#define GAME_H

#define START_POSITION_CHAR 's'
#define FINISH_CHAR '0'
#define BORDER_CHAR '#'
#define KEY_CHAR '*'
#define FINISH_COLOR COLOR_RED
#define KEY_COLOR COLOR_YELLOW

typedef struct 
{
    int count;
    short color;
}Keys;

void game_setup(); // Bereitet das Terminal für das Spiel vor
void game_end(); // Beendet das Spiel und stellt das Terminal wieder her
void draw_Game(int *startX, int *startY, char* levname); // Zeichnet das Spielfeld

#endif // GAME_H