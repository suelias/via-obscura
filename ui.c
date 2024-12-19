#include <ncurses.h>
#include <unistd.h>  
#include <string.h>
#include "header_files/ui.h"
#include "header_files/utils.h"
#include "header_files/maze.h" 
#include "header_files/game.h" 




void print_at_hight(char* Text, int ycoord, int xpos, bool animation)    //xpos == -1 -> centerd
{                                                               
    int terminalsizex, terminalsizey;
    get_terminal_size_center(&terminalsizex, &terminalsizey);
    char* current = Text;                                             
    int xcoord;                                                      

    if(xpos == -1)                                              //if -1 then centerd
    {
        int textLength = 0;                                      //get textLength 
        while (*current != '\0')                                      
        {
            textLength++;
            current++;
        }
        xcoord = (int)(terminalsizex-textLength/2);     

    }else if (xpos > 0 && xpos <terminalsizex*2)             //Errorcheck
    {
        xcoord = xpos;
    }else                                                       
    {
        return;
    }
    

    move(ycoord,xcoord);                                                  
    current = Text;                                             
    while (*current != '\0') 
    {
        addch(*current);                                         
        current++;                                              

        if(animation)                                        
        {
            usleep((int)(30000));                               
        }
        refresh();                                             
    }
}

int selectedLevel;  //init global var

void print_start_screen(int amountLevel)
{
    selectedLevel = 1;
    int terminalsizex, terminalsizey;
    get_terminal_size_center(&terminalsizex, &terminalsizey);
    clear();
    set_color(COLOR_MAGENTA);
    print_at_hight("Via Obscura - Der dunkle Weg",(int)terminalsizey/2,-1,true);    // -1 = print centered
    reset_color();

    int ycenter = terminalsizey;
    for(int i = 0; i<amountLevel; i++)            
    {
        char c[17];
        sprintf(c,"Level %d",i+1);
        print_at_hight(c,(ycenter + i*2),-1,false);
        usleep(300000);
    }
    set_color(COLOR_YELLOW);                                    
    move(terminalsizey,terminalsizex-4);
    addch('>');
    move(terminalsizey,terminalsizex+4);
    addch('<');
    reset_color();
    refresh();
}

int update_start_screen(int keyInput, int levelCount)
{
    int terminalsizex, terminalsizey;
    get_terminal_size_center(&terminalsizex, &terminalsizey);

    int ycoord = terminalsizey+2*(selectedLevel-1); //translate level into y coord

    if(keyInput == KEY_UP || keyInput == KEY_DOWN)
    {
        move(ycoord,terminalsizex-4);
        addch(' ');
        move(ycoord,terminalsizex+4);
        addch(' ');
        switch (keyInput)
        {
        case KEY_UP:
            ycoord -= 2;
            break;
        case KEY_DOWN:
            ycoord += 2;
            break;
        default:
            break;
        }
        if(ycoord<terminalsizey)            //wraps selection at edges
        {
            ycoord = terminalsizey + 2*(levelCount-1);
        }
        if(ycoord>terminalsizey + 2*(levelCount-1))
        {
            ycoord = terminalsizey;
        }
        
        set_color(COLOR_YELLOW);
        move(ycoord,terminalsizex-4);
        addch('>');
        move(ycoord,terminalsizex+4);
        addch('<');
        reset_color();
        refresh();
        selectedLevel = (ycoord-terminalsizey)/2+1;
        return selectedLevel;
    }
    return selectedLevel;
}

bool check_start_size(int levelAmount)
{
    int maxX, maxY;
    get_terminal_size_center(&maxX,&maxY);

    if(maxX <25 || maxY < levelAmount*2-1)
    {
        game_end();
        printf("\n\nERROR: Terminal too small!!!\n\n");
        return false;
    }else
    {
        return true;
    }
}

void print_end_screen(bool winCheck) 
{
    clear();
    int terminalSizeX, terminalSizeY;
    get_terminal_size_center(&terminalSizeX, &terminalSizeY);

    char documentName[50];

    if(winCheck)
    {
        strcpy(documentName,WIN_PATH);
    } else
    {
        strcpy(documentName,GAMEOVER_PATH);
    }
    
    FILE* fp = fopen(documentName, "r");    

    if(fp == NULL)                      //Errorcheck
    {                    
        mvprintw(0, 0, "Error: Could not open file %s", documentName);
        refresh();
        return;
    }
                                        
    int mapSizeX, mapSizeY;
    get_map_size(&mapSizeX, &mapSizeY, documentName);

    

    
    int row = (int)((terminalSizeY)-mapSizeY/2);    //startvalues to CENTER map
    int column = (int)((terminalSizeX)-mapSizeX/2); 
    

    char current;

    set_color(COLOR_YELLOW);
    while ((current = fgetc(fp)) != EOF) 
    {

        if(current == '\n') 
        {                           
            row++;
            column = (int)((terminalSizeX)-mapSizeX/2);   //column set to startvalue after \n
        } else 
        {
            mvprintw(row, column++, "%c", current); 
        }
    }
    reset_color();
    print_at_hight("press <ENTER> to restart",(int)3*terminalSizeY/2,-1,true); 
    print_at_hight("press any key to return to start", (int)(3*terminalSizeY/2)+2,-1,true);       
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

void reset_color()                           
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