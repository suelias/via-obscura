#include <ncurses.h>
#include <string.h>
#include "header_files/ui.h"
#include "header_files/utils.h"
#include "header_files/maze.h"
#include <unistd.h>  
#include <time.h>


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
        x = (int)((get_terminal_size_x_center())-charcount/2);          //we set x to the middle of console - half of the text


    }else if (xpos > 0 && xpos <get_terminal_size_x())             //if xpos is in range it makes sense and we set x to xpos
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

int print_Start_Screen()
{
    clear();
    struct Leveldat level1;                             //struct for level1
    level1.name = "Level 1";                            
    level1.filename = "lev1.txt";

    struct Leveldat level2;                             //struct for level2
    level2.name = "Level 2";
    level2.filename = "lev2.txt";

    struct Leveldat level3;                             //struct for level3
    level3.name = "Level 3";
    level3.filename = "lev3.txt";

    
    set_Color(COLOR_MAGENTA);
    print_At_Hight("Via Obscura - Der dunkle Weg",(int)get_terminal_size_y()/4,-1,1);    //print in thr center (but y just 1/4 down) and with animation Title (via...)
    reset_Color();

    int y1 = (int)get_terminal_size_y_center();
    for(int i = 0; i<3; i++)
    {
        char c[8];
        sprintf(c,"Level %d",i+1);
        print_At_Hight(c,(y1 + i*2),-1,0);
        usleep(300000);
    }
    set_Color(COLOR_YELLOW);
    move((int)get_terminal_size_y_center(),(int)(get_terminal_size_x_center())-4);
    addch('>');
    move((int)get_terminal_size_y_center(),(int)(get_terminal_size_x_center())+4);
    addch('<');
    reset_Color();
        
    refresh();
    return y1;
    
}

int start_input(int y1, int keyInput)
{
    if(keyInput == KEY_UP || keyInput == KEY_DOWN)
    {
        move(y1,(int)(get_terminal_size_x_center())-4);
        addch(' ');
        move(y1,(int)(get_terminal_size_x_center())+4);
        addch(' ');
        switch (keyInput)
        {
        case KEY_UP:
            y1 -= 2;
            break;
        case KEY_DOWN:
            y1 += 2;
            break;
        default:
            break;
        }
        if(y1<(int)(get_terminal_size_y_center()))
        {
            y1 = (int)(get_terminal_size_y_center()) + 4;
        }
        if(y1>(int)(get_terminal_size_y_center()) + 4)
        {
            y1 = (int)(get_terminal_size_y_center());
        }
        
        set_Color(COLOR_YELLOW);
        move(y1,(int)(get_terminal_size_x_center())-4);
        addch('>');
        move(y1,(int)(get_terminal_size_x_center())+4);
        addch('<');
        reset_Color();
        refresh();
        return y1;
    }
    return y1;
}

void draw_bye_bye_screen(bool winCheck) 
{
    clear();

    char documentName[20];

    if(winCheck)
    {
        strcpy(documentName,"win.txt");
    } else
    {
        strcpy(documentName,"gameover.txt");
    }
    
    FILE* fp = fopen(documentName, "r");     //open file and READ ("r")

    if(fp == NULL)                      //Errorcheck
    {                    
        mvprintw(0, 0, "Error: Could not open file %s", documentName);
        refresh();
        return;
    }
                                        
    int mapsizex = get_Map_Size_x(documentName);    //get sizes
    int mapsizey = get_Map_Size_y(documentName);
    int terminalsizex = get_terminal_size_x_center();
    int terminalsizey = get_terminal_size_y_center();

    

    
    int row = (int)((terminalsizey)-mapsizey/2);    //startvalues to CENTER map
    int column = (int)((terminalsizex)-mapsizex/2); 
    

    char current;

    set_Color(COLOR_YELLOW);
    while ((current = fgetc(fp)) != EOF) 
    {

        if(current == '\n') 
        {                           
            row++;
            column = (int)((terminalsizex)-mapsizex/2);   //column set to startvalue after \n
        } else 
        {
            mvprintw(row, column++, "%c", current); 
        }
    }
    reset_Color();
    print_At_Hight("press <ENTER> to restart",(int)3*terminalsizey/2,-1,1); 
    print_At_Hight("press any key to return to start", (int)(3*terminalsizey/2)+2,-1,1);       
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