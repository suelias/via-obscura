#ifndef PLAYER_H
#define PLAYER_H

extern int keyCount;
extern bool gameWon;

typedef struct {
    int x;
    int y;
    char symbol;
    short color;
} Player;

bool draw_Charakter(Player *player); // Zeichnet den Charakter
bool handle_input(Player *player, int input);


#endif // PLAYER_H