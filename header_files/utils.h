#ifndef UTILS_H
#define UTILS_H

int get_Terminal_Size_x(void); // Gibt die Breite des Terminals zurück
int get_Terminal_Size_y(void); // Gibt die Höhe des Terminals zurück
int is_valid_move(int input);
int timer(int timestart);
int start_timer();
void timer2(long clockspeed,int* mil, int *sec,int  *min);
long get_Clock();

#endif // UTILS_H