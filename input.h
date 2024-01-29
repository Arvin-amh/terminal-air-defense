#ifndef INPUT_H
#define INPUT_H

#include <ncurses.h>

typedef struct {
    int y, x;
    bool active;
} Ammo;

extern Ammo ammos[];
extern int ammo_count;

void create_window(WINDOW *win);
void update_plane_shape(int *counter, WINDOW *win, int *y, int *x);
void move_up(int *new_y, int *counter, WINDOW *win, int *y, int *x);
void move_down(int *new_y, int max_y, WINDOW *win, int *y, int *x);
void move_left(int *new_x, WINDOW *win, int *y, int *x);
void move_right(int *new_x, int max_x, WINDOW *win, int *y, int *x);
void fire_ammo(int *y, int *x);
void handle_input(char c, int *y, int *x, int *counter, WINDOW *win, int max_y, int max_x);

#endif