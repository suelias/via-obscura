#ifndef MAZE_H
#define MAZE_H

int get_map_size_x(char* filename); // Gibt die Breite der Karte zurück
int get_map_size_y(char* filename); // Gibt die Höhe der Karte zurück
void draw_map(int *startX, int *startY, char* levname);

#endif // MAZE_H