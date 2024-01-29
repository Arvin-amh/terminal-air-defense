#include "globals.h"
#include <ncurses.h>
#include <time.h>
#include <stdlib.h>

void draw_plus(int y, int x) {
    // Remove the previous shape
    mvwprintw(stdscr, y - 1, x, "   ");
    mvwprintw(stdscr, y, x, "   ");
    mvwprintw(stdscr, y + 1, x, "   ");
    // Draw the new shape
    attron(COLOR_PAIR(2));
    mvwprintw(stdscr, y, x, " ");
    attroff(COLOR_PAIR(2));
    attron(COLOR_PAIR(1));
    mvwprintw(stdscr, y, x+1, " ");
    attroff(COLOR_PAIR(1));
    attron(COLOR_PAIR(2));
    mvwprintw(stdscr, y, x+2, " ");
    attroff(COLOR_PAIR(2));
    attron(COLOR_PAIR(1));
    mvwprintw(stdscr, y+1, x, "   ");
    attroff(COLOR_PAIR(1));
    attron(COLOR_PAIR(2));
    mvwprintw(stdscr, y+2, x, " ");
    attroff(COLOR_PAIR(2));
    attron(COLOR_PAIR(1));
    mvwprintw(stdscr, y+2, x+1, " ");
    attroff(COLOR_PAIR(1));
    attron(COLOR_PAIR(2));
    mvwprintw(stdscr, y+2, x+2, " ");
    attroff(COLOR_PAIR(2));
}
void move_plus_down() {
    for (int i = 0; i < healerCount; i++) {
        if (healers[i].display_as_plus)
            healers[i].y++;
    }
}
void clear_healer(int y, int x) {
    mvprintw(y, x, "     ");
    mvprintw(y+1, x, "     ");
    mvprintw(y+2, x, "     ");
}

void draw_healer(int y, int x) {
    attron(COLOR_PAIR(8));
    mvprintw(y, x,   "_________");
    mvprintw(y+1, x, "  ,-'-.____()");
    mvprintw(y+2, x, " (__+__.--\"\"\"");
    mvprintw(y+3, x, " -'--'-");
    attroff(COLOR_PAIR(8));
}

void update_healer_position(Healer *healer) {
    if (healer->active) {
        healer->y += 1;
    }
}

void handle_healer_spawn() {
    healers[healerCount].x = rand() % (SCREEN_WIDTH-20) + 5;
    healers[healerCount].y = 0;
    healers[healerCount].hit_points = 3; // For example, each fighter takes 3 hits to destroy
    healers[healerCount].active = true;
    healers[healerCount].display_as_plus = false ;
    healerCount++;
}

void draw_healers() {
    for (int i = 0; i < healerCount; i++) {
        if (healers[i].active) {
            draw_healer(healers[i].y, healers[i].x);
        }
    }
}

void update_healers(int healerspawner) {
    for (int i = 0; i < healerCount; i++) {
        if (healerspawner % (10-HEALER_SPEED) == 0) {
            update_healer_position(&healers[i]);
        }
    }
}
void check_healer_collisions(int plane_x, int plane_y, int *plane_health) {
    for (int i = 0; i < healerCount; i++) {
        if (healers[i].active) {
        for (int j = 0; j < PLANE_WIDTH; j++) {
            for (int k = 0; k < PLANE_HEIGHT; k++) {
                    if (plane_x + j == healers[i].x && plane_y + k == healers[i].y && (*plane_health) < 100) {
                        (*plane_health) += 10; // reduce health by 10
                        healers[i].active = false; // deactivate the bomber
                    }
                }
            }
        }
    }
}
void check_plus_collisions(int plane_x, int plane_y, int *plane_health) {
    for (int i = 0; i < healerCount; i++) {
        if (!healers[i].active && healers[i].display_as_plus) {
            for (int j = 0; j < PLANE_WIDTH; j++) {
                for (int k = 0; k < PLANE_HEIGHT; k++) {
                    if (plane_x + j >= healers[i].x && plane_x + j <= healers[i].x + 2 &&
                        plane_y + k >= healers[i].y && plane_y + k <= healers[i].y + 2 ){
                        if ((*plane_health) < 100)
                            (*plane_health) += 10; // increase health by 10
                        healers[i].display_as_plus = false; // remove the ++
                    }
                }
            }
        }
    }
}

void handle_healer(int *healerspawner,int *x,int *y, int *health){
    if (*healerspawner % HEALER_SPAWN_SPEED == 0)
        handle_healer_spawn();
    update_healers(*healerspawner);
    check_healer_collisions(*x, *y, health);
    draw_healers();
    (*healerspawner)++;
}
