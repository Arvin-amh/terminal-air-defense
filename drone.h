#ifndef DRONE_H
#define DRONE_H
void draw_drone(int y, int x);
void move_drone(int * dronespawner , int plane_x, int plane_y);
void spawn_drone();
void draw_drones();
void check_drone_collisions(int plane_x, int plane_y, int *plane_health);
void handle_drone(int *dronespawner, int *x, int *y, int *health);
void check_enemy_collisions();
#endif