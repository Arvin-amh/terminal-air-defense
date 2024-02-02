#include "globals.h"
void clear_ammo(int y, int x) {
    mvprintw(y, x, " ");
}

void update_ammo_position(Ammo *ammo) {
    if (ammo->active)
        ammo->y -=2;
    else
        clear_ammo(ammo->y, ammo->x);
}

void draw_ammo(int y, int x) {
    attron(COLOR_PAIR(1));
    mvprintw(y, x, " ");
    attroff(COLOR_PAIR(1));
}

void update_ammos(int *frame_count) {
    for (int i = 0; i < ammo_count; i++) {
        if (ammos[i].active)
            draw_ammo(ammos[i].y, ammos[i].x);
        if (*frame_count % AMMO_SPEED == 0) {
            update_ammo_position(&ammos[i]);
        }
    }
}