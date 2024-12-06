#include <ncurses.h>
#include <string.h>
#include "header_files/ui.h"
#include "header_files/utils.h"
#include <unistd.h>  

void print_At_Hight(char* Text, int y, int xpos, int animation)   //animation ==> boolean (1=true) | y = ycoords | Text = text u wanna print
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
        x = (int)((get_Terminal_Size_x()/2)-charcount/2);          //we set x to the middle of console - half of the text


    }else if (xpos > 0 && xpos <get_Terminal_Size_x())             //if xpos is in range it makes sense and we set x to xpos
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

void print_Start_Screen()
{
    struct Leveldat level1;                             //struct for level1
    level1.name = "Level 1";                            
    level1.filename = "lev1.txt";

    struct Leveldat level2;                             //struct for level2
    level2.name = "Level 2";
    level2.filename = "lev2.txt";

    struct Leveldat level3;                             //struct for level3
    level2.name = "Level 3";
    level2.filename = "lev3.txt";


    set_Color(COLOR_MAGENTA);
    print_At_Hight("Via Obscura - Der dunkle Weg",(int)get_Terminal_Size_y()/4,-1,1);    //print in thr center (but y just 1/4 down) and with animation Title (via...)
    reset_Color();
    usleep((int)(300000));                                                          //wait
    print_At_Hight(level1.name,(int)get_Terminal_Size_y()/2,-1,0);                       //print in the middle (x and y middle) without animation level1.name
    usleep((int)(300000));                                                          //wait
    print_At_Hight(level2.name,(int)get_Terminal_Size_y()/2+2,-1,0);                     //print in the middle (2 lines under prev lev) without animation level2.name
    usleep((int)(300000));
    print_At_Hight(level3.name,(int)get_Terminal_Size_y()/2+4,-1,0);
    mvprintw((int)get_Terminal_Size_x()/2-4,(int)get_Terminal_Size_y()/2,"◆");
}

//------------------------change Color-------------------------------------------

void set_Color(short color)
{
    switch (color)                          //Define color pair 1 as selected Color for text on black background
    {
    case COLOR_MAGENTA:
        init_pair(1, COLOR_MAGENTA, COLOR_BLACK); 
        attron(COLOR_PAIR(1));  
        break;
    case COLOR_YELLOW:
        init_pair(2, COLOR_YELLOW, COLOR_BLACK); 
        attron(COLOR_PAIR(2));      
        break;
    case COLOR_RED:
        init_pair(3, COLOR_RED, COLOR_BLACK);
        attron(COLOR_PAIR(3));  
        break;
    case COLOR_GREEN:
        init_pair(4, COLOR_GREEN, COLOR_BLACK);
        attron(COLOR_PAIR(4));  
        break;
    case COLOR_BLUE:
        init_pair(5, COLOR_BLUE, COLOR_BLACK);
        attron(COLOR_PAIR(5));  
        break;
    case COLOR_CYAN:
        init_pair(6, COLOR_CYAN, COLOR_BLACK);
        attron(COLOR_PAIR(6));  
        break;
    case COLOR_WHITE:
        init_pair(7, COLOR_WHITE, COLOR_BLACK);
        attron(COLOR_PAIR(7));  
        break;
    default:
        break;
    }
                      //turns color-attribut (Pair 1 (the one e defiend)) on
}

void reset_Color()                           //turns color-attribut off
{
    attroff(COLOR_PAIR(1));
    attroff(COLOR_PAIR(2));
    attroff(COLOR_PAIR(3));
    attroff(COLOR_PAIR(4));
    attroff(COLOR_PAIR(5));
    attroff(COLOR_PAIR(6));
    attroff(COLOR_PAIR(7));                
}

//---------------------------