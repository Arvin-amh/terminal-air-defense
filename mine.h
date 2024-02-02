#ifndef MINE_H
#define MINE_H

#include <ncurses.h>
#include <stdbool.h>
#include <time.h>
#include "globals.h" // include this to use the AirMine struct and the global variables

void clear_air_mine(int y, int x);
void update_air_mine_position(AirMine *airMine);
void draw_air_mine(int y, int x);
void handle_mine_spawn();
void ammocollisonwithairmine();
void handle_airmine(int *airMineSpawner ,int *x,int *y, int *health);
void check_air_mine_collisions(int plane_x, int plane_y, int *plane_health);

#endif