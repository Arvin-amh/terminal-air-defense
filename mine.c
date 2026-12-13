#include "globals.h"

void clear_air_mine(int y, int x) {
    mvprintw(y, x, "     ");
    mvprintw(y+1, x, "     ");
    mvprintw(y+2, x, "     ");
}

void draw_air_mine(int y, int x) {
    attron(COLOR_PAIR(7));
    mvprintw(y, x, "     ");
    mvprintw(y+1, x, " ");
    attroff(COLOR_PAIR(7));
    attron(COLOR_PAIR(2));
    mvprintw(y+1, x+1, "   ");
    attroff(COLOR_PAIR(7));
    attron(COLOR_PAIR(7));
    mvprintw(y+1, x+4, " ");
    mvprintw(y+2, x, "     ");
    attroff(COLOR_PAIR(7));
}

void update_air_mine_position(AirMine *airMine) {
    if (airMine->active) {
        airMine->y += 1;
    }
}

void handle_air_mine_spawn() {
    airMines[airMineCount].x = rand() % (SCREEN_WIDTH-20) + 5;
    airMines[airMineCount].y = 0;
    airMines[airMineCount].active = true;
    airMines[airMineCount].hit_points = AIR_MINE_HEALTH;
    airMineCount++;
}


void update_air_mines(int airMineSpawner) {
    for (int i = 0; i < airMineCount; i++) {
        if (airMines[i].active) {
            draw_air_mine(airMines[i].y, airMines[i].x);
        }
        if (airMineSpawner % (10-AIR_MINE_SPEED) == 0) {
            update_air_mine_position(&airMines[i]);
        }
    }
}

void check_air_mine_collisions(int plane_x, int plane_y, int *plane_health) {
    for (int i = 0; i < airMineCount; i++) {
        if (airMines[i].active) {
            for (int j = 0; j < PLANE_WIDTH; j++) {
                for (int k = 0; k < PLANE_HEIGHT; k++) {
                    if (plane_x + j >= airMines[i].x && plane_x + j <= airMines[i].x + 5 && 
                        plane_y + k >= airMines[i].y && plane_y + k <= airMines[i].y + 2) {
                        (*plane_health) -= AIRMINE_DAMAGE;
                        airMines[i].active = false;
                        return ;
                    }
                }
            }
        }
    }
}

static void ammocollisionwithairmine(int *score) {
    for (int i = 0; i < airMineCount; i++) {
        if (airMines[i].active) {
            for (int j = 0; j < ammo_count; j++) {
                bool collision_detected = false;
                for (int dx = -1; dx <= 4 && !collision_detected; dx++) {
                    for (int dy = -2; dy <= 2 && !collision_detected; dy++) {
                        if (ammos[j].y == airMines[i].y + dy && ammos[j].x == airMines[i].x + dx && ammos[j].active) {
                            airMines[i].hit_points--;
                            ammos[j].active = false;
                            collision_detected = true;
                            *score += 10 ;
                        }
                    }
                }
            }
            if (airMines[i].hit_points <= 0) {
                clear_air_mine(airMines[i].y, airMines[i].x);
                airMines[i].active = false;
            }
        }
    }
}

void handle_airmine(int *airMineSpawner, int *x, int *y, int *health, int *score) {
    if (*airMineSpawner % AIR_MINE_SPAWN_SPEED == 0)
        handle_air_mine_spawn();
    update_air_mines(*airMineSpawner);
    check_air_mine_collisions(*x, *y, health);
    ammocollisionwithairmine(score);
    (*airMineSpawner)++;
}