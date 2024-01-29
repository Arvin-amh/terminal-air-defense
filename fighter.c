#include "globals.h"
#include <ncurses.h>
#include <time.h>
#include <stdlib.h>
void clear_fighter(int y, int x) {
    mvprintw(y, x, "     ");
    mvprintw(y+1, x, "     ");
    mvprintw(y+2, x, "     ");
}

void draw_fighter(int y, int x) {
    attron(COLOR_PAIR(4));
    mvprintw(y, x,   "            .-. ");
    mvprintw(y+1, x, "'-._'--'  \\_| |_/  '--'_.-'");
    mvprintw(y+2, x, "    '-._  \\ | | /  _.-'");
    mvprintw(y+3, x, "        `-.^| |^.-'");
    mvprintw(y+4, x, "           `\\=/`");
    attroff(COLOR_PAIR(4));
}
void draw_fire(int y, int x) {
    attron(COLOR_PAIR(2));
    mvprintw(y, x, "|");
    attroff(COLOR_PAIR(2));
}
void drop_fire(int y, int x) {
    Fire new_fire;
    new_fire.y = y+4;
    new_fire.x = x+13;
    new_fire.active = true;

    fires[fire_count] = new_fire;
    fire_count++;
}
void update_fighter_position(Fighter *fighter) {
    if (fighter->active) {
        fighter->y += 1;
        if (rand() % 100 < FIRE_RATE) { 
            drop_fire(fighter->y, fighter->x);
        }
    }
}
void update_fire_position(Fire *fire) {
    if (fire->active) {
        fire->y++;
    }
}
void handle_fighter_spawn() {
    fighters[fighterCount].x = rand() % (SCREEN_WIDTH-20) + 5;
    fighters[fighterCount].y = 0;
    fighters[fighterCount].active = true;
    fighters[fighterCount].hit_points = 3; // For example, each fighter takes 3 hits to destroy
    fighterCount++;
}
void draw_fighters() {
    for (int i = 0; i < fighterCount; i++) {
        if (fighters[i].active) {
            draw_fighter(fighters[i].y, fighters[i].x);
        }
    }
}
void draw_fires() {
    for (int i = 0; i < fire_count; i++) {
        if (fires[i].active) {
            draw_fire(fires[i].y, fires[i].x);
        }
    }
}
void update_fighters_and_fires(int fighterspawner) {
    for (int i = 0; i < fighterCount; i++) {
        if (fighterspawner % (10-FIGHTER_SPEED) == 0) {
            update_fighter_position(&fighters[i]);
        }
    }
    for (int i = 0; i < fire_count; i++) {
        if (fighterspawner % (10-FIRE_SPEED) == 0) {
            update_fire_position(&fires[i]);
        }
    }
}
void check_fighter_collisions(int plane_x, int plane_y, int *plane_health) {
    for (int i = 0; i < fighterCount; i++) {
        if (fighters[i].active) {
        for (int j = 0; j < PLANE_WIDTH; j++) {
            for (int k = 0; k < PLANE_HEIGHT; k++) {
                    if (plane_x + j == fighters[i].x +13 && plane_y + k == fighters[i].y + 4) {
                        (*plane_health) -= 10; // reduce health by 10
                        fighters[i].active = false; // deactivate the bomber
                    }
                }
            }
        }
    }
}
void check_fire_collisions(int plane_x, int plane_y, int *plane_health) {
    for (int i = 0; i < fire_count; i++) {
        if (fires[i].active) {
        for (int j = 0; j < PLANE_WIDTH; j++) {
            for (int k = 0; k < PLANE_HEIGHT; k++) {
                    if (plane_x + j == fires[i].x && plane_y + k == fires[i].y) {
                        (*plane_health) -= 10; // reduce health by 10
                        fires[i].active = false; // deactivate the bomber
                    }
                }
            }   
        }
    }
}

void handle_fighter(int *fighterspawner ,int *x,int *y, int *health){
    if (*fighterspawner % FIGHTER_SPAWN_SPEED == 0)
        handle_fighter_spawn();
    update_fighters_and_fires(*fighterspawner);
    check_fighter_collisions(*x, *y, health);
    check_fire_collisions(*x, *y, health);
    draw_fighters();
    draw_fires();
    (*fighterspawner)++;
}
