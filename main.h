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
#endif