#ifndef PLAYER_H
#define PLAYER_H

typedef struct {
    int x;
    int y;
    char symbol;
} Player;

void drawCharakter(Player *player); // Zeichnet den Charakter
void handle_input(Player *player, char move);
int is_valid_move(char input);
#endif // PLAYER_H