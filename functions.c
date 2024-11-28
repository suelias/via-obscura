#include <stdio.h>
#include <ncurses.h>                    //used for interface interaction and input
#include "main.h"                       //include interface of main-functions
#include <stdlib.h>                     // standard C-bib
#include <signal.h>
#include <string.h>                     //manupulation of chars and strings
#include <unistd.h>                     //sleepfunction




//------------------------Game Setup (and close)------------------------------

void gameSetup()
{
    initscr();                          //starts ncruses-Mode
    cbreak();                           //schaltet zeilenpuffer aus
    noecho();                           //kein visuelles Feedback auf tastaturinput
    keypad(stdscr, 1);                  //stdscr ist das Window (bei uns standartscreen) auf true gestezt für keypad also keys können im standart screen eingelesen werden
    timeout(100000);                    //timeout für eingabe. in ms
    curs_set(0);                        //curser wird auf null gesetzt 
    start_color();                      //initialise colorsupport
    
}

void gameEnd() {
    nocbreak();                         // re-enable line buffering
    echo();                             // re-enable echo
    keypad(stdscr, 0);                  // disable keypad input for stdscr
    timeout(-1);                        // disable input timeout
    curs_set(1);                        // show cursor
    endwin();                           // ends ncurses mode
}

//------------------------paint Gamefield----------------------------------------

void drawGame(int *startX, int *startY, char* levname) {
    clear();                            //clear the screen



    FILE* fp = fopen(levname, "r");     //open file

    if(fp == NULL)                      //check if open file was a succsess
    {
        mvprintw(0,0,"Error");          //print at top left cornor "Error" (mvprintw explained a few lines down)
        refresh();                      //refresh to show changes
        return;                         //end
    }   


    int mapsizex = getMapSizex(levname);                    //get values.
    int mapsizey = getMapSizey(levname);
    int terminalsizex = getTerminalSizex();
    int terminalsizey = getTerminalSizey();


    char c;                                                 //the current char
    int z = (int)((terminalsizey/2)-mapsizey/2);            //zeilen start (middle of terminal - half of the map lenght)
    int s = (int)((terminalsizex/2)-mapsizex/2);            //spalten start
    int foundStart = 0;                                     //foundStart works as boolean, if true -> position in board where charakter starts found


    while ((c = fgetc(fp))!=EOF)        //do it as long as u get chars 
    {                                   //c=fgetc(fp) because every time u do fgetc(fp) the next time u get the next char
        //8=====D//                     //so we just change the char to the next at the beginn of the procedure
        if(c == '\n')                   //if Zeilenumbruch then no print just z +1 and s back to zero
        {
            z++;
            s=(int)((terminalsizex/2)-mapsizex/2);      //start at the s coord we calculated a few lines up
            
        }else   { 
            if(foundStart != 1 && c == ' ') //finds first free spot in board
            {
                *startX = z;
                *startY = s;
                foundStart = 1;
            }                           
            mvprintw(z,s++,"%c",c);     // at the "coords" z and s you print "%c" (a char) and what char u ask, the char c! siu
        }
    }
    fclose(fp);                         //close doc 
    refresh();                          //refresh the screen to show changes
}

//------------------------draw Charakter-----------------------------------------

void drawCharakter(int x, int y, char symbol)
{
    move(x,y);                          //brings cursor to position x,y
    attron(COLOR_PAIR(2));              //prints yellow on black backgorund
    addch(symbol);                      //add symbol to position of cursor
    attroff(COLOR_PAIR(2));             //print normal again
    refresh();                          //refreshes display for charakter movement
}

//------------------------getMapsize---------------------------------------------

int getMapSizex(char* filename)         //input == filename;
{
FILE* fp =fopen(filename, "r");         //open file

if(fp == NULL)                          //safety check
{
    return 0;
}

int xcoord=0;                           
while(fgetc(fp)!='\n')                  //count until u get the first \n
{
    xcoord++;
}
fclose(fp);                             //close doc IMPORTANT
return xcoord;
}

int getMapSizey(char* filename)         //same as top
{
FILE* fp =fopen(filename, "r");

if(fp == NULL)                          //safety check
{
    return 0;
}

int ycoord=1;                           //if ycoord = O, we wouldnt count the last row
char c;
while((c=fgetc(fp))!=EOF)               //go through until end of doc
{
    if(c=='\n')                         //just count if u gat a \n
    {
        ycoord++;
    }
    
}
fclose(fp);                             //close doc
return ycoord;
}

//------------------------getTerminalSize----------------------------------------

int getTerminalSizex(void)              //the getmax is a method frome ncurses and tells u the max x or y coord of the window
{                                       //in our case the standartscreen.
    return getmaxx(stdscr);             //get x
}

int getTerminalSizey(void)
{
    return getmaxy(stdscr);             //get y
}

//------------------------print in the middle at hight xy------------------------

void printAtHight(char* Text, int y, int xpos, int animation)   //animation ==> boolean (1=true) | y = ycoords | Text = text u wanna print
{                                                               //xpos = xpos of print but if xpos == -1 than print in the center of the terminal
    char* c = Text;                                             //c is initialized extra so that it can be moved and set back to text
    int x;                                                      //is going to be the x coord

    if(xpos == -1)                                              //if -1 then it should be printed in the middle of the terminal
    {
        int charcount = 0;                                      //We count all the chars to determine at which point we have to start 
        while (*c != '\0')                                      //printing in the console so that it is really in the middle
        {
            charcount++;
            c++;
        }
        x = (int)((getTerminalSizex()/2)-charcount/2);          //we set x to the middle of console - half of the text


    }else if (xpos > 0 && xpos <getTerminalSizex())             //if xpos is in range it makes sense and we set x to xpos
    {
        x = xpos;
    }else                                                       //else we have an error
    {
        return;
    }
    

    move(y,x);                                                  //move curser to x,y (move is a function of ncurses)

    c = Text;                                                   //c is set back to the first char of Array
    while (*c != '\0') {
        addch(*c);                                              //prints char on witch c points at the current curserposition and 
//                                                              //shifts curser one to the rigth(addch is function of ncurses)
        c++;                                                    //pointer c is shifted to the next char


        if(animation==1)                                        //if "animationmode" is true --> drawing effect
        {
            usleep((int)(30000));                               //wait to get drawingeffect
        }
        refresh();                                              //refresh to refresh
    }
}

//------------------------print Startscreen--------------------------------------

void printStartScreen()
{
    struct Leveldat level1;                             //struct for level1
    level1.name = "Level 1";                            
    level1.filename = "lev1.txt";

    struct Leveldat level2;                             //struct for level2
    level2.name = "Level 2";
    level2.filename = "lev2.txt";

    setColor(COLOR_YELLOW);
    printAtHight("Via Obscura - Der dunkle Weg",(int)getTerminalSizey()/4,-1,1);    //print in thr center (but y just 1/4 down) and with animation Title (via...)
    resetColor();
    usleep((int)(300000));                                                          //wait
    printAtHight(level1.name,(int)getTerminalSizey()/2,-1,0);                       //print in the middle (x and y middle) without animation level1.name
    usleep((int)(300000));                                                          //wait
    printAtHight(level2.name,(int)getTerminalSizey()/2+2,-1,0);                     //print in the middle (2 lines under prev lev) without animation level2.name
}

//------------------------change Color-------------------------------------------

void setColor(short color)
{
    switch (color)                          //Define color pair 1 as selected Color for text on black background
    {
    case COLOR_MAGENTA:
        init_pair(1, COLOR_MAGENTA, COLOR_BLACK);   
        break;
    case COLOR_YELLOW:
        init_pair(1, COLOR_YELLOW, COLOR_BLACK);      
        break;
    case COLOR_RED:
        init_pair(1, COLOR_RED, COLOR_BLACK);
        break;
    case COLOR_GREEN:
        init_pair(1, COLOR_GREEN, COLOR_BLACK);
        break;
    case COLOR_BLUE:
        init_pair(1, COLOR_BLUE, COLOR_BLACK);
        break;
    case COLOR_CYAN:
        init_pair(1, COLOR_CYAN, COLOR_BLACK);
        break;
    case COLOR_WHITE:
        init_pair(1, COLOR_WHITE, COLOR_BLACK);
        break;
    default:
        break;
    }
    attron(COLOR_PAIR(1));                  //turns color-attribut (Pair 1 (the one e defiend)) on
}

void resetColor()                           //turns color-attribut off
{
    attroff(COLOR_PAIR(1));                 
}

//---------------------------