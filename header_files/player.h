#ifndef PLAYER_H
#define PLAYER_H


typedef struct {
    int x;
    int y;
    char symbol;
    short color;
} Player;

bool draw_Charakter(Player *player); // Zeichnet den Charakter
bool handle_input(Player *player, int move);


#endif // PLAYER_H