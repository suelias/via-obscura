#ifndef UTILS_H
#define UTILS_H

#define LEVEL_1_PATH "txt_files/lev1.txt"
#define LEVEL_2_PATH "txt_files/lev2.txt"
#define LEVEL_3_PATH "txt_files/lev3.txt"
#define HIGHSCORE_1_PATH "txt_files/highscore1.txt"
#define HIGHSCORE_2_PATH "txt_files/highscore2.txt"
#define HIGHSCORE_3_PATH "txt_files/highscore3.txt"
#define BORDER_CHAR '#'

int get_terminal_size_x(void); // Gibt die Breite des Terminals zurück
int get_terminal_size_x_center(void);
int get_terminal_size_y(void); // Gibt die Höhe des Terminals zurück
int get_terminal_size_y_center(void);
int is_valid_move(int input);
void get_level_path(int ycurservalue, char* path);
void get_highscore_path(int ycurservalue, char* path);
bool handle_end_user_input(int keyInput, bool* showStart, bool* gameRunning);
bool add_highscore(int score, char* highscorepath);
void display_highscore(bool newhighscore, bool isWin, char* highscorefilename);
void print_time();
void init_time();
int get_time();
bool is_border_hit(char* current);


#endif // UTILS_H