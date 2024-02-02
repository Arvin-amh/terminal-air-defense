#include "globals.h"

int drone_spawn_counter = 0;
int drone_move_counter = 0;

void draw_drone(int y, int x) {
    attron(COLOR_PAIR(9));
    mvaddstr(y, x, "    \\    /");
    mvaddstr(y + 1, x, "_____-/\\-_____");
    mvaddstr(y + 2, x, "    \\_/\\_/");
    attroff(COLOR_PAIR(9));
}

void clear_drone(int y, int x) {
    mvaddstr(y, x, "        ");
    mvaddstr(y + 1, x, "      ");
    mvaddstr(y + 2, x, "       ");
}
void draw_drones() {
    for (int i = 0; i < droneCount; i++) {

    }
}

void move_drone(int dronespawner,int plane_x, int plane_y) {
    for (int i = 0; i < droneCount; i++) {
        if (drones[i].active) {
            draw_drone(drones[i].y, drones[i].x);
        }
        if (dronespawner % (10-DRONE_SPEED) == 0) {
            if (drones[i].x < plane_x) {
                drones[i].x++;
            } else if (drones[i].x > plane_x) {
                drones[i].x--;
            }
            if (drones[i].y < plane_y) {
                drones[i].y++;
            } else if (drones[i].y > plane_y) {
                drones[i].y--;
            }
        }
    }
}


void spawn_drone() {
    drones[droneCount].x = rand() % SCREEN_WIDTH;
    drones[droneCount].y = 0;
    drones[droneCount].active = true;
    drones[droneCount].hit_points = DRONE_HEALTH;
    droneCount++;
}
void check_drone_collisions(int plane_x, int plane_y, int *plane_health) {
    for (int i = 0; i < droneCount; i++) {
        if (drones[i].active) {
            if (drones[i].x >= plane_x - 6 && drones[i].x <= plane_x +10 && drones[i].y >= plane_y -3 &&  drones[i].y <= plane_y +8 ) {
                (*plane_health) -= DRONE_DAMAGE;
                drones[i].active = false; 
            }
            for (int j = 0; j < ammo_count; j++) {
                if (ammos[j].x >= drones[i].x && ammos[j].x <= drones[i].x +15 && ammos[j].y >= drones[i].y && ammos[j].y <= drones[i].y +3 && ammos[j].active) {
                    drones[i].hit_points--;
                    ammos[j].active = false;
                }
                if (drones[i].hit_points <= 0) {
                    drones[i].active = false;
                }
            }
        }
    }
}
void check_enemy_collisions() {
    for (int i = 0; i < droneCount; i++) {
        if (drones[i].active) {
            for (int j = 0; j < airMineCount ; j++) {
                if (airMines[j].active) {
                    if (drones[i].x >= airMines[j].x && drones[i].x <= airMines[j].x + 5 && drones[i].y >= airMines[j].y && drones[i].y <= airMines[j].y + 3) {
                        drones[i].active = false;
                        airMines[j].active = false;
                        break;
                    }
                }
            }
            for (int j = 0; j < fighterCount ; j++) {
                if (fighters[j].active) {
                    if (drones[i].x >= fighters[j].x && drones[i].x <= fighters[j].x + 12 && drones[i].y >= fighters[j].y && drones[i].y <= fighters[j].y + 5) {
                        drones[i].active = false;
                        fighters[j].active = false;
                        break;
                    }
                }
            }
            for (int j = 0; j < bomber_count ; j++) {
                if (bombers[j].active) {
                    if (drones[i].x >= bombers[j].x && drones[i].x <= bombers[j].x + 15 && drones[i].y >= bombers[j].y && drones[i].y <= bombers[j].y + 3) {
                        drones[i].active = false;
                        bombers[j].active = false;
                        break;
                    }
                }
            }
        }
    }
}
void handle_drone(int *dronespawner, int *x, int *y, int *health) {
    if (*dronespawner % DRONE_SPAWN_SPEED == 0)
        spawn_drone();
    move_drone(*dronespawner,*x, *y);
    check_drone_collisions(*x, *y, health);
    //check_enemy_collisions();

    (*dronespawner)++;
}