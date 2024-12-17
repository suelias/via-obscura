#include <ncurses.h>
#include "header_files/game.h"
#include "header_files/ui.h"
#include "header_files/player.h"


void get_map_size(int* x, int* y, char* filename)
{
    FILE* fp =fopen(filename, "r");    

    if(fp == NULL)                        
    {
        return;
    }

    int xmax=0, ymax=1;

    char current;   //fgetc keeps jumping on every call, so it only called once per run and stored

    while((current= fgetc(fp))!='\n')                  
    {
        xmax++;
    }
    *x = xmax;

    while((current=fgetc(fp))!=EOF)   
    {
        if(current=='\n')                         
        {
            ymax++;
        }
    }
    *y = ymax;

    fclose(fp);
}

void draw_map(int *startX, int *startY, char* levName) 
{
    clear();
    keyCount = 0;                       //map is printed new so set keycount back to 0 and count new

    FILE* fp = fopen(levName, "r");     //open file and READ ("r")

    if(fp == NULL)                      //Errorcheck
    {                    
        mvprintw(0, 0, "Error: Could not open file %s", levName);
        refresh();
        return;
    }
                                        
    int mapsizex, mapsizey;
    get_map_size(&mapsizex, &mapsizey, levName);
    int terminalsizex, terminalsizey; 
    get_terminal_size_center(&terminalsizex, &terminalsizey);
     

    if(mapsizex == -1 || mapsizey == -1)    //Errorcheck
    {
        mvprintw(0,0,"Error: Could not get map size");
        refresh();
        fclose(fp);
        return;
    }


    char current;
    int row = (int)((terminalsizey)-mapsizey/2);    //startvalues to CENTER map
    int column = (int)((terminalsizex)-mapsizex/2); 
    bool foundStart = false; 
    

    while ((current = fgetc(fp)) != EOF) 
    {
        if(current == '\n') 
        {                           
            row++;
            column = (int)((terminalsizex)-mapsizex/2);   //column set to startvalue after \n
        } else 
        {
            
            if(!foundStart && current == START_POSITION_CHAR)
            {
                *startX = column;   //if startposition found: set player coords
                *startY = row;
                foundStart = true;  
            } 

            mvprintw(row, column++, "%c", current); 

            if(current != '#')         //go back to the position an print the special char again in color
            {
                set_color(COLOR_MAGENTA);
                move(row, column-1);        
                addch(current);
                reset_color();
            }
            if(current == KEY_CHAR)         //go back to the position an print the special char again in color
            {
                keyCount++;
                set_color(KEY_COLOR);
                move(row, column-1);        
                addch(current);
                reset_color();
            }
            if(current == FINISH_CHAR)    
            {
                set_color(FINISH_COLOR);
                move(row, column-1);
                addch(current);
                reset_color();
            }
        }
    }
    fclose(fp);
    refresh();
}

bool error_check(char* levelName)   //soll checken ob terminal groß genug ist für level displayen sonst game running = false und break;
{
    int mapx, mapy;
    get_map_size(&mapx, &mapy, levelName);

    int terminalx, terminaly;
    get_terminal_size_center(&terminalx, &terminaly);

    terminalx*=2;       //because we got just center value 
    terminaly*=2;

    if(mapx <=terminalx && mapy <= terminaly)
    {
        return true;
    }
    
    return false;
}