#include <stdio.h>
#include "header_files/maze.h"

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