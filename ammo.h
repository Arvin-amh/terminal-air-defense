#ifndef AMMO_H
#define AMMO_H
#include "globals.h"
void clear_ammo(int y, int x);
void update_ammo_position(Ammo *ammo);
void draw_ammo(int y, int x);
void update_ammos(int *frame_count);
#endif