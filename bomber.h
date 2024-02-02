#ifndef BOMBER_H
#define BOMBER_H

#include "globals.h"

void spawn_bomber();
void check_bomber_collisions(int x, int y, int *health);
void draw_bombers();
void draw_bombs();
void drop_bomb(int y, int x);
void update_bomber_position(Bomber *bomber);
void update_bomb_position(Bomb *bomb);
void update_bombers_and_bombs(int bomberspawner);
void check_bomb_collisions(int plane_x, int plane_y, int *plane_health);
void handle_bomber(int *frame_count ,int *x,int *y, int *health);
void clear_bomber(int y, int x);
void ammocollisonwithbomber();

#endif