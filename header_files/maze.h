#ifndef MAZE_H
#define MAZE_H

void get_map_size(int* x, int* y, char* filename);
void draw_map(int *startX, int *startY, char* levName);
bool error_check(char* levelName);

#endif // MAZE_H