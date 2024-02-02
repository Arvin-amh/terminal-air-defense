#ifndef INPUT_H
#define INPUT_H

#include <ncurses.h>
#include "globals.h"

void create_window(WINDOW *win);
void update_plane_shape(int *counter, WINDOW *win, int *y, int *x);
void update_plane_shape2(int *counter, WINDOW *win, int *y, int *x);
void move_up(int *counter, WINDOW *win, int *y, int *x);
void move_down(int *counter,int max_y, WINDOW *win, int *y, int *x);
void move_left( WINDOW *win, int *y, int *x);
void move_right( int max_x, WINDOW *win, int *y, int *x);
void fire_ammo(int *y, int *x);
void handle_input(char c, int *y, int *x, int *counter, WINDOW *win, int max_y, int max_x);

#endif