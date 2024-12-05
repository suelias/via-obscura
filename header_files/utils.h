#ifndef UTILS_H
#define UTILS_H

int get_Terminal_Size_x(void); // Gibt die Breite des Terminals zurück
int get_Terminal_Size_y(void); // Gibt die Höhe des Terminals zurück
int is_valid_move(int input);
void start_timer();
int stop_timer();
#endif // UTILS_H