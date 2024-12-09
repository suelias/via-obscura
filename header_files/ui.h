#ifndef UI_H
#define UI_H

void print_at_hight(char* Text, int higth, int xpos, int animation); // Druckt Text an einer bestimmten Höhe
int print_start_screen(); // Druckt den Startbildschirm
void set_color(short color);
void reset_color();
int start_input(int y1, int keyInput);
void draw_bye_bye_screen(bool winCheck);


#endif // UI_H