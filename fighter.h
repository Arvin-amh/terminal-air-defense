#ifndef FIGHTER_H
#define FIGHTER_H
#include <stdbool.h>
#include <ncurses.h>
#include <time.h>
#include "globals.h"
void clear_fighter(int y, int x);
void update_fighter_position(Fighter *fighter);
void draw_fighter(int y, int x);
void handle_fighter_spawn();
void handle_fighter(int *fighterspawner ,int *x,int *y, int *health);
void check_fighter_collisions(int plane_x, int plane_y, int *plane_health);
void draw_fire(int y, int x);
void drop_fire(int y, int x);
void update_fire_position(Fire *fire);
void update_fighters_and_fires(int fighterspawner) ;
void ammocollisionwithfighter();
#endif