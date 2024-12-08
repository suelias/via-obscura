#ifndef UTILS_H
#define UTILS_H

int get_terminal_size_x(void); // Gibt die Breite des Terminals zurück
int get_terminal_size_x_center(void);
int get_terminal_size_y(void); // Gibt die Höhe des Terminals zurück
int get_terminal_size_y_center(void);
int is_valid_move(int input);
/*int timer(int timestart);
int start_timer();
long get_Clock();*/
void get_level_path(int ycurservalue, char* path);
bool handle_end_user_input(int keyInput, bool* showStart, bool* gameRunning);
void add_highscore(double score);
void display_highscore();

#endif // UTILS_H