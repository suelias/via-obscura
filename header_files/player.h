#ifndef PLAYER_H
#define PLAYER_H

typedef struct {
    int x;
    int y;
    char symbol;
    short color;
} Player;

int drawCharakter(Player *player); // Zeichnet den Charakter
int handle_input(Player *player, int move);

#endif // PLAYER_H