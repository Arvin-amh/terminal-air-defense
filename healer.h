#ifndef HEALER_H
#define HEALER_H
#include <stdbool.h>
#include <ncurses.h>
#include <time.h>
#include "globals.h"
void move_plus_down();
void draw_plus(int y, int x) ;
void clear_healer(int y, int x);
void check_plus_collisions(int plane_x, int plane_y, int *plane_health);
void draw_healer(int y, int x);
void update_healer_position(Healer *healer);
void handle_healer_spawn();
void draw_healers();
void update_healers(int healerspawner);
void check_healer_collisions(int plane_x, int plane_y, int *plane_health);
void handle_healer(int *healerspawner,int *x,int *y, int *health);
void ammocollisionwithhealer();
#endif