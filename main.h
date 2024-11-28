#ifndef MAIN_H
#define MAIN_H



void gameSetup();                                           //Terminal prepared for game
void gameEnd();                                             //uno-reverse to gameSetup
void drawGame(int *startX, int *startY, char*levname);      //draws Gamepitch
void drawCharakter(int x, int y, char symbol);              //no comment
int getMapSizex(char* filename);                            //get the x size of a map in a file (JUST TAKES A LOOK AT THE FIRST LINE!!!!)
int getMapSizey(char* filename);                            //            "
int getTerminalSizex(void);                                 //get the x size of the terminal
int getTerminalSizey(void);                                 //            "
void printAtHight(char* Text, int higth, int xpos, int animation);         //prints a Text (just oneliner) at the hight u want an xcoord with nice animation (if xcoord <0 then in the center)
void printStartScreen();                                    //prints the startscreen
void setColor(short color);                                 //sets Color of chars to Color u put in and background is always black
void resetColor();                                          //resets color u have to use this one after setColor



struct Leveldat                                             //simplyfies way to store level information
{
    char* name;
    char* filename;
    char* highscorefilename;
};


#endif