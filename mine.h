#ifndef MINE_H
#define MINE_H

#include <ncurses.h>
#include <stdbool.h>
#include <time.h>
#include "globals.h" // include this to use the AirMine struct and the global variables

void clear_air_mine(int prev_y, int prev_x);
void update_air_mine_position(AirMine *airMine);
void draw_air_mine(int y, int x);
void handle_mine_spawn();
void check_collision_with_ship(int airMineIndex, int x, int y, WINDOW *win, int max_y, int max_x, int *score, int *health , time_t start_time);
void handle_airmine(int *airMineMoveCounter, int *y, int *x, WINDOW *win, int max_y, int max_x, int score,int *health , time_t start_time);

#endif