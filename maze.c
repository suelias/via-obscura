#include <stdio.h>
#include <ncurses.h>
#include <stdlib.h>
#include "header_files/maze.h"
#include "header_files/game.h"
#include "header_files/utils.h"
#include "header_files/ui.h"
#include "header_files/player.h"

int get_Map_Size_x(char* filename)         
{
    FILE* fp =fopen(filename, "r");         

    if(fp == NULL)                        
    {
        return 0;
    }

    int xcoord=0;                           
    while(fgetc(fp)!='\n')                  
    {
        xcoord++;
    }
    fclose(fp);                             
    return xcoord;
}

int get_Map_Size_y(char* filename)         
{
    FILE* fp =fopen(filename, "r");

    if(fp == NULL)                          
    {
        return 0;
    }

    int ycoord=1;                           
    char current;
    while((current=fgetc(fp))!=EOF)               
    {
        if(current=='\n')                         
        {
            ycoord++;
        }
    }
    fclose(fp);                             
    return ycoord;
}

void draw_map(int *startX, int *startY, char* levname) 
{
    clear();
    keyCount = 0;
    /*
    char filepath[256];
    snprintf(filepath, sizeof(filepath), "../LevelFiles/%s", levname);
    */

    FILE* fp = fopen(levname, "r");     //open file and READ ("r")

    if(fp == NULL)                      //Errorcheck
    {                    
        mvprintw(0, 0, "Error: Could not open file %s", levname);
        refresh();
        return;
    }
                                        
    int mapsizex = get_Map_Size_x(levname);    //get sizes
    int mapsizey = get_Map_Size_y(levname);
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

            if(current == KEY_CHAR)
            {
                keyCount++;
                set_Color(KEY_COLOR);
                move(row, column-1);
                addch(current);
                reset_Color();
            }
            if(current == FINISH_CHAR)    
            {
                set_Color(FINISH_COLOR);
                move(row, column-1);
                addch(current);
                reset_Color();
            }
               
        }
    }
    fclose(fp);
    refresh();
}