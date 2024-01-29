#include "mine.h"
#include "globals.h"
#include <stdlib.h>
#include "gameover.h"

void clear_air_mine(int y, int x) {
    mvprintw(y, x, "     ");
    mvprintw(y+1, x, "     ");
    mvprintw(y+2, x, "     ");
}

void update_air_mine_position(AirMine *airMine) {
    airMine->prev_x = airMine->x;
    airMine->prev_y = airMine->y;
    airMine->y++;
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

void handle_mine_spawn() {
    if (rand() % 100 < MINE_SPAWN_CHANCE && airMineCount < MAX_AIR_MINES) {
        airMines[airMineCount].x = rand() % SCREEN_WIDTH;
        airMines[airMineCount].y = 0;
        airMines[airMineCount].active = true;
        airMines[airMineCount].hit_points = 3; // For example, each air mine takes 3 hits to destroy
        airMineCount++;
    }
}

void check_collision_with_ship(int airMineIndex, int x, int y, WINDOW *win, int max_y, int max_x, int *score, int *health , time_t start_time) {
    for (int j = 0; j < PLANE_WIDTH; j++) {
        for (int k = 0; k < PLANE_HEIGHT; k++) {
            if (airMines[airMineIndex].x == x + j && airMines[airMineIndex].y == y + k) {
                (*health) -= 10; // reduce health by 10
                // Clear and deactivate the air mine
                clear_air_mine(airMines[airMineIndex].y, airMines[airMineIndex].x);
                airMines[airMineIndex].active = false;
            }
        }
    }
}

void handle_airmine(int *airMineMoveCounter, int *y, int *x, WINDOW *win, int max_y, int max_x, int score,int *health , time_t start_time) {
    handle_mine_spawn();
    (*airMineMoveCounter)++;
    if (*airMineMoveCounter >= AIR_MINE_MOVE_DELAY) {
        for (int i = 0; i < airMineCount; i++) {
            if (airMines[i].active) {
                clear_air_mine(airMines[i].prev_y, airMines[i].prev_x);
                update_air_mine_position(&airMines[i]);
                check_collision_with_ship(i, *x, *y, win, max_y, max_x, &score, health , start_time);
            }
        }
        *airMineMoveCounter = 0;
    }
    for (int i = 0; i < airMineCount; i++) {
        if (airMines[i].active) {
            draw_air_mine(airMines[i].y, airMines[i].x);
            check_collision_with_ship(i, *x, *y, win, max_y, max_x, &score, health , start_time);
        }
    }
}