#ifndef PLAYER_H
#define PLAYER_H
#include "utils.h"

extern int keyCount;
extern bool gameWon;

typedef struct {
    int x;
    int y;
    char symbol;
    short color;
} Player;

bool draw_charakter(Player *player); // Zeichnet den Charakter
bool handle_input(Player *player, int input);
bool new_player_location_check(Player* player, char* current);
void key_check(char* chartToCheck);
void game_won_check(char* charToCheck);


#endif // PLAYER_H