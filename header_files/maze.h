#ifndef MAZE_H
#define MAZE_H

void get_map_size(int* x, int* y, char* fileName);
void draw_map(int *startX, int *startY, char* levName);
bool is_terminal_big_enough(char* levelName);

#endif // MAZE_H