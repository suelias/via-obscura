#include <ncurses.h>
#include <unistd.h>  
#include <string.h>
#include "header_files/ui.h"
#include "header_files/utils.h"
#include "header_files/maze.h" 




void print_at_hight(char* Text, int ycoord, int xpos, bool animation)   //animation ==> boolean (1=true) | y = ycoords | Text = text u wanna print
{                                                               //xpos = xpos of print but if xpos == -1 than print in the center of the terminal
    int terminalsizex, terminalsizey;
    get_terminal_size_center(&terminalsizex, &terminalsizey);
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
        xcoord = (int)(terminalsizex-textLength/2);     

    }else if (xpos > 0 && xpos <terminalsizex*2)             //Errorcheck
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

        if(animation)                                        //if "animationmode" is true --> drawing effect
        {
            usleep((int)(30000));                               
        }
        refresh();                                             
    }
}

int selectedLevel = 1;  //muss in print start screen wieder auf eins gesetzt werden

void print_start_screen(int amountLevel)
{
    selectedLevel = 1;
    int terminalsizex, terminalsizey;
    get_terminal_size_center(&terminalsizex, &terminalsizey);
    clear();
    set_color(COLOR_MAGENTA);
    print_at_hight("Via Obscura - Der dunkle Weg",(int)terminalsizey/2,-1,true);    //print in thr center (but y just 1/4 down) and with animation Title
    reset_color();

    int ycenter = terminalsizey;
    for(int i = 0; i<amountLevel; i++)                                    //print the 3 Level selections on start screen
    {
        char c[17];
        sprintf(c,"Level %d",i+1);
        print_at_hight(c,(ycenter + i*2),-1,false);
        usleep(300000);
    }
    set_color(COLOR_YELLOW);                                    //print yellow arrows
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

    int ycoord = terminalsizey+2*(selectedLevel-1);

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
        if(ycoord<terminalsizey)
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

void get_level_path(int level, char* levelPath, char* highscorePath)
{
    switch (level)
    {
    case 1:
        strcpy(levelPath, LEVEL_1_PATH);
        strcpy(highscorePath, HIGHSCORE_1_PATH);
        break;
    case 2:
        strcpy(levelPath, LEVEL_2_PATH);
        strcpy(highscorePath, HIGHSCORE_2_PATH);
        break;
    case 3:
        strcpy(levelPath, LEVEL_3_PATH);
        strcpy(highscorePath, HIGHSCORE_3_PATH);
        break;
    default:
        strcpy(levelPath, "ERROR no such lev");
        strcpy(highscorePath, "ERROR no such lev");
        break;
    }
}

void draw_bye_bye_screen(bool winCheck) 
{
    clear();
    int terminalsizex, terminalsizey;
    get_terminal_size_center(&terminalsizex, &terminalsizey);

    char documentName[50];

    if(winCheck)
    {
        strcpy(documentName,WIN_PATH);
    } else
    {
        strcpy(documentName,GAMEOVER_PATH);
    }
    
    FILE* fp = fopen(documentName, "r");     //open file and READ ("r")

    if(fp == NULL)                      //Errorcheck
    {                    
        mvprintw(0, 0, "Error: Could not open file %s", documentName);
        refresh();
        return;
    }
                                        
    int mapsizex, mapsizey;
    get_map_size(&mapsizex, &mapsizey, documentName);

    

    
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
    print_at_hight("press <ENTER> to restart",(int)3*terminalsizey/2,-1,true); 
    print_at_hight("press any key to return to start", (int)(3*terminalsizey/2)+2,-1,true);       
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