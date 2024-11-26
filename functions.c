#include <stdio.h>
#include <ncurses.h>                    //used for interface interaction and input
#include "main.h"                       //include interface of main-functions
#include <stdlib.h>                     // standard C-bib
#include <signal.h>
#include <string.h>                     //manupulation of chars and strings





//---------------------------Game Setup (and close)------------------------------
/*
Es fehlt noch die ermittlung der 
windowgröße umd das "Spielfeld" daran anzupassen.
fraglich inwieweit umsetzbar weil map ja durch die 
spielfeldgröße vorgegeben ist und nicht 
durch die windowgröße.
*/

void gameSetup()
{
    initscr();                          //starts ncruses-Mode
    cbreak();                           //schaltet zeilenpuffer aus
    noecho();                           //kein visuelles Feedback auf tastaturinput
    keypad(stdscr, 1);                  //stdscr ist das Window (bei uns standartscreen) auf true gestezt für keypad also keys können im standart screen eingelesen werden
    timeout(100000);                    //timeout für eingabe. in ms
    curs_set(0);                        //curser wird auf null gesetzt 

    
}

void gameEnd() {
    nocbreak();                         // re-enable line buffering
    echo();                             // re-enable echo
    keypad(stdscr, 0);                  // disable keypad input for stdscr
    timeout(-1);                        // disable input timeout
    curs_set(1);                        // show cursor
    endwin();                           // ends ncurses mode
}


//----------------------paint Gamefield-----------------------------------------------------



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




//-------------------------------draw Charakter----------------------------------------

void drawCharakter(int x, int y, char symbol)
{
    move(x,y);                          //brings cursor to position x,y
    addch(symbol);                      //add symbol to position of cursor
    refresh();                          //refreshes display for charakter movement
}

//-----------------------------------getMapsize-----------------------------------------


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

//--------------------------------------getTerminalSize-------------------------------------

int getTerminalSizex(void)              //the getmax is a method frome ncurses and tells u the max x or y coord of the window
{                                       //in our case the standartscreen.
    return getmaxx(stdscr);             //get x
}

int getTerminalSizey(void)
{
    return getmaxy(stdscr);             //get y
}

//------------------------------------------------------------------------------------------