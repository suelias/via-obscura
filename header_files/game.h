#ifndef GAME_H
#define GAME_H
#define START_POSITION_CHAR 's'

typedef struct 
{
    int count;
    short color;
}Keys;

void game_Setup(); // Bereitet das Terminal für das Spiel vor
void game_End(); // Beendet das Spiel und stellt das Terminal wieder her
void draw_Game(int *startX, int *startY, char* levname, int* count); // Zeichnet das Spielfeld

#endif // GAME_H