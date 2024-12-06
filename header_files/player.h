#ifndef PLAYER_H
#define PLAYER_H


typedef struct {
    int x;
    int y;
    char symbol;
    short color;
} Player;

bool draw_Charakter(Player *player, int* count); // Zeichnet den Charakter
bool handle_input(Player *player, int input, int* count);


#endif // PLAYER_H