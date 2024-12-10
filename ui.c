#include <ncurses.h>
#include <string.h>
#include "header_files/ui.h"
#include "header_files/utils.h"
#include "header_files/maze.h"
#include <unistd.h>  
#include <time.h>


void print_at_hight(char* Text, int ycoord, int xpos, int animation)   //animation ==> boolean (1=true) | y = ycoords | Text = text u wanna print
{                                                               //xpos = xpos of print but if xpos == -1 than print in the center of the terminal
    char* current = Text;                                             //c is initialized extra so that it can be moved and set back to text
    int xcoord;                                                      

    if(xpos == -1)                                              //if -1 then it should be printed in the middle of the terminal
    {
        int textLength = 0;                                      //We count all the chars to determine at which point we have to start 
        while (*current != '\0')                                      
        {
            textLength++;
            current++;
        }
        xcoord = (int)((get_terminal_size_x_center())-textLength/2);     

    }else if (xpos > 0 && xpos <get_terminal_size_x())             //Errorcheck
    {
        xcoord = xpos;
    }else                                                       
    {
        return;
    }
    

    move(ycoord,xcoord);                                                  
    current = Text;                                             //c set back to the first char
    while (*current != '\0') 
    {
        addch(*current);                                         
        current++;                                              

        if(animation==1)                                        //if "animationmode" is true --> drawing effect
        {
            usleep((int)(30000));                               
        }
        refresh();                                             
    }
}

int print_start_screen()
{
    clear();
    
    set_color(COLOR_MAGENTA);
    print_at_hight("Via Obscura - Der dunkle Weg",(int)get_terminal_size_y()/4,-1,1);    //print in thr center (but y just 1/4 down) and with animation Title
    reset_color();

    int ycenter = (int)get_terminal_size_y_center();
    for(int i = 0; i<3; i++)                                    //print the 3 Level selections on start screen
    {
        char c[8];
        sprintf(c,"Level %d",i+1);
        print_at_hight(c,(ycenter + i*2),-1,0);
        usleep(300000);
    }

    set_color(COLOR_YELLOW);                                    //print yellow arrows
    move((int)get_terminal_size_y_center(),(int)(get_terminal_size_x_center())-4);
    addch('>');
    move((int)get_terminal_size_y_center(),(int)(get_terminal_size_x_center())+4);
    addch('<');
    reset_color();
    refresh();
    return ycenter;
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
        
        set_color(COLOR_YELLOW);
        move(y1,(int)(get_terminal_size_x_center())-4);
        addch('>');
        move(y1,(int)(get_terminal_size_x_center())+4);
        addch('<');
        reset_color();
        refresh();
        return y1;
    }
    return y1;
}

void draw_bye_bye_screen(bool winCheck) 
{
    clear();

    char documentName[50];

    if(winCheck)
    {
        strcpy(documentName,"txt_files/win.txt");
    } else
    {
        strcpy(documentName,"txt_files/gameover.txt");
    }
    
    FILE* fp = fopen(documentName, "r");     //open file and READ ("r")

    if(fp == NULL)                      //Errorcheck
    {                    
        mvprintw(0, 0, "Error: Could not open file %s", documentName);
        refresh();
        return;
    }
                                        
    int mapsizex = get_map_size_x(documentName);    //get sizes
    int mapsizey = get_map_size_y(documentName);
    int terminalsizex = get_terminal_size_x_center();
    int terminalsizey = get_terminal_size_y_center();

    

    
    int row = (int)((terminalsizey)-mapsizey/2);    //startvalues to CENTER map
    int column = (int)((terminalsizex)-mapsizex/2); 
    

    char current;

    set_color(COLOR_YELLOW);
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
    reset_color();
    print_at_hight("press <ENTER> to restart",(int)3*terminalsizey/2,-1,1); 
    print_at_hight("press any key to return to start", (int)(3*terminalsizey/2)+2,-1,1);       
}

//------------------------change Color-------------------------------------------

void set_color(short color)
{
    switch (color)                          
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
}

void reset_color()                           //turns color-attribut off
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