#ifndef UI_H
#define UI_H

struct Leveldat                                             //simplyfies way to store level information
{
    char* name;
    char* filename;
    char* highscorefilename;
};



void printAtHight(char* Text, int higth, int xpos, int animation); // Druckt Text an einer bestimmten Höhe
void printStartScreen(); // Druckt den Startbildschirm

#endif // UI_H