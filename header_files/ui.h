#ifndef UI_H
#define UI_H

struct Leveldat                                             //simplyfies way to store level information
{
    char* name;
    char* filename;
    char* highscorefilename;
};

void print_At_Hight(char* Text, int higth, int xpos, int animation); // Druckt Text an einer bestimmten Höhe
int print_Start_Screen(); // Druckt den Startbildschirm
void set_Color(short color);
void reset_Color();
int start_input(int y1, int keyInput);
void draw_bye_bye_screen(bool winCheck);


#endif // UI_H