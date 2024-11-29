#ifndef PLAYER_H
#define PLAYER_H

typedef struct {
    int x;
    int y;
    char symbol;
    short color;
} Player;

void drawCharakter(Player *player); // Zeichnet den Charakter
void handle_input(Player *player, int move);

#endif // PLAYER_H