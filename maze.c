#include <stdio.h>
#include "header_files/maze.h"

int getMapSizex(char* filename)         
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

int getMapSizey(char* filename)         
{
FILE* fp =fopen(filename, "r");

if(fp == NULL)                          
{
    return 0;
}

int ycoord=1;                           
char c;
while((c=fgetc(fp))!=EOF)               
{
    if(c=='\n')                         
    {
        ycoord++;
    }
}
fclose(fp);                             
return ycoord;
}