#include <ncurses.h>
#include "header_files/game.h"
#include "header_files/ui.h"
#include "header_files/player.h"


void get_map_size(int* x, int* y, char* filename)
{
    FILE* fp =fopen(filename, "r");    

    if(fp == NULL)                                          //checking for error
    {
        return;
    }

    int xmax=0, ymax=1;

    char current;   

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
    keyCount = 0;                      

    FILE* fp = fopen(levName, "r");     

    if(fp == NULL)                      
    {                    
        mvprintw(0, 0, "Error: Could not open file %s", levName);
        refresh();
        return;
    }
                                        
    int mapSizeX, mapSizeY;
    get_map_size(&mapSizeX, &mapSizeY, levName);
    int terminalSizeX, terminalSizeY; 
    get_terminal_size_center(&terminalSizeX, &terminalSizeY);
     

    if(mapSizeX == -1 || mapSizeY == -1)    
    {
        mvprintw(0,0,"Error: Could not get map size");
        refresh();
        fclose(fp);
        return;
    }


    char current;
    int row = (int)((terminalSizeY)-mapSizeY/2);            //centers map
    int column = (int)((terminalSizeX)-mapSizeX/2); 
    bool foundStart = false; 
    

    while ((current = fgetc(fp)) != EOF) 
    {
        if(current == '\n') 
        {                           
            row++;
            column = (int)((terminalSizeX)-mapSizeX/2);     //column set to startvalue after \n
        } else 
        {
            
            if(!foundStart && current == START_POSITION_CHAR)
            {
                *startX = column;                          //if startposition found: set player coords
                *startY = row;  
                foundStart = true;  
            } 
            if(current == '#')
            {   
                mvprintw(row, column++, "%c", current); 
            }
            else 
            {
                column++;
            }

            if(current != '#')                              //change the color of special chars
            {
                set_color(COLOR_MAGENTA);
                move(row, column-1);        
                addch(current);
                reset_color();
            }
            if(current == KEY_CHAR)         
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

bool is_terminal_big_enough(char* levelName)                       
{
    int mapX, mapY;
    get_map_size(&mapX, &mapY, levelName);

    int terminalX, terminalY;
    get_terminal_size_center(&terminalX, &terminalY);

    terminalX*=2;                                       
    terminalY*=2;

    if(mapX <=terminalX && mapY <= terminalY)
    {
        return true;
    }
    
    return false;
}