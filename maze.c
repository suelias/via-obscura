#include <stdio.h>
#include "../header_files/maze.h"

int getMapSizex(char* filename) {
    FILE* fp = fopen(filename, "r");
    if(fp == NULL) return -1;

    int size = 0;
    char c;
    while((c = fgetc(fp)) != '\n' && c != EOF) {
        size++;
    }
    fclose(fp);
    return size;
}

int getMapSizey(char* filename) {
    FILE* fp = fopen(filename, "r");
    if(fp == NULL) return -1;

    int size = 0;
    char c;
    while((c = fgetc(fp)) != EOF) {
        if(c == '\n') size++;
    }
    fclose(fp);
    return size;
}