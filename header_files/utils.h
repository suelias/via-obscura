#ifndef UTILS_H
#define UTILS_H

#define LEVEL_1_PATH "txt_files/lev1.txt"
#define LEVEL_2_PATH "txt_files/lev2.txt"
#define LEVEL_3_PATH "txt_files/lev3.txt"
#define HIGHSCORE_1_PATH "txt_files/highscore1.txt"
#define HIGHSCORE_2_PATH "txt_files/highscore2.txt"
#define HIGHSCORE_3_PATH "txt_files/highscore3.txt"
#define WIN_PATH "txt_files/win.txt"
#define GAMEOVER_PATH "txt_files/gameover.txt"
#define BORDER_CHAR '#'

void get_terminal_size_center(int* x, int* y);
int is_valid_move(int input);
bool handle_end_user_input(int keyInput, bool* showStart, bool* gameRunning);
bool add_highscore(int score, char* highscorepath);
void display_highscore(bool newhighscore, bool isWin, char* highscorefilename);
void print_time();
void init_time();
int get_time();
bool is_border_hit(char* current);
void get_level_path(int level, char* levelPath, char* highscorePath);
bool esc_game(int inputKey);




#endif // UTILS_H