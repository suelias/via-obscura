#ifndef GAME_H
#define GAME_H



void gameSetup(); // Bereitet das Terminal für das Spiel vor
void gameEnd(); // Beendet das Spiel und stellt das Terminal wieder her
void drawGame(int *startX, int *startY, char* levname); // Zeichnet das Spielfeld

#endif // GAME_H