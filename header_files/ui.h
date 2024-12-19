#ifndef UI_H
#define UI_H

void print_at_hight(char* Text, int higth, int xpos, bool animation); // Druckt Text an einer bestimmten Höhe
void set_color(short color);
void reset_color();
void print_end_screen(bool winCheck);
void print_start_screen(int amountLevel);
int update_start_screen(int keyInput, int levelCount);
void get_level_path(int level, char* levelPath, char* highscorePath);
bool check_start_size(int levelAmount);

#endif // UI_H