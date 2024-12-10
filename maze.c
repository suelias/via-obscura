#include <stdio.h>
#include <ncurses.h>
#include <stdlib.h>
#include "header_files/maze.h"
#include "header_files/game.h"
#include "header_files/utils.h"
#include "header_files/ui.h"
#include "header_files/player.h"

int get_map_size_x(char* filename)         
{
    FILE* fp =fopen(filename, "r");         

    if(fp == NULL)                        
    {
        return 0;
    }

    int xmax=0;    
    while(fgetc(fp)!='\n')                  
    {
        xmax++;
    }

    fclose(fp);                             
    return xmax;
}

int get_map_size_y(char* filename)         
{
    FILE* fp =fopen(filename, "r");

    if(fp == NULL)                          
    {
        return 0;
    }

    int ymax=1;                           
    char current;   //fgetc keeps jumping on every call, so it only called once per run and stored

    while((current=fgetc(fp))!=EOF)   
    {
        if(current=='\n')                         
        {
            ymax++;
        }
    }

    fclose(fp);                             
    return ymax;
}

void draw_map(int *startX, int *startY, char* levname) 
{
    clear();
    keyCount = 0;                       //map is printed new so set keycount back to 0 and count new

    FILE* fp = fopen(levname, "r");     //open file and READ ("r")

    if(fp == NULL)                      //Errorcheck
    {                    
        mvprintw(0, 0, "Error: Could not open file %s", levname);
        refresh();
        return;
    }
                                        
    int mapsizex = get_map_size_x(levname);    //get sizes
    int mapsizey = get_map_size_y(levname);
    int terminalsizex = get_terminal_size_x_center();
    int terminalsizey = get_terminal_size_y_center();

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