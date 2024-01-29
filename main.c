
#include "input.h"
#include "plane.h"
#include "globals.h"
#include "mine.h"
#include "gameover.h"
#include "menu.h"
#include "bomber.h"
#include "fighter.h"
#include "healer.h"

#include <ncurses.h>
#include <menu.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>

Ammo ammos[100];
int ammo_count = 0;
AirMine airMines[3000];
Bomber bombers[MAX_BOMBERS];
Bomb bombs[MAX_BOMBS];
int bomber_count = 0;
int bomb_count = 0;
int airMineCount = 0;
Fighter fighters[MAX_FIGHTERS];
int fighterCount = 0;
Fire fires[MAX_FIRES];
int fire_count = 0 ;
Healer healers[MAX_HEALERS];
int healerCount = 0;


void clear_ammo(int y, int x) {
    mvprintw(y, x, " ");
}

void update_ammo_position(Ammo *ammo) {
    if (ammo->active)
        ammo->y--;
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
        clear_ammo(ammos[i].y, ammos[i].x);
        if (*frame_count % AMMO_SPEED == 0) {
            update_ammo_position(&ammos[i]);
        }
        if (ammos[i].active)
            draw_ammo(ammos[i].y, ammos[i].x);
    }
    (*frame_count) ++ ;
}

void ammocollisonwithairmine(){
    for (int i = 0; i < airMineCount; i++) {
        if (airMines[i].active) {
            // Check for a collision with the ammo
            for (int j = 0; j < ammo_count; j++) {
                bool collision_detected = false;
                for (int dx = -2; dx <= 4 && !collision_detected; dx++) {
                    for (int dy = -2; dy <= 2 && !collision_detected; dy++) {
                        if (ammos[j].y == airMines[i].y + dy && ammos[j].x == airMines[i].x + dx && ammos[j].active) {
                            // Decrease the hit points of the air mine
                            airMines[i].hit_points--;

                            // Deactivate the ammo immediately when a collision happens
                            ammos[j].active = false;

                            // Set the flag to true to exit the loops
                            collision_detected = true;
                        }
                    }
                }
            }
            // If the air mine has no more hit points, clear it and deactivate it
            if (airMines[i].hit_points <= 0) {
                clear_air_mine(airMines[i].y, airMines[i].x);
                airMines[i].active = false;
            }
        }
    }
}
void ammocollisonwithbomber(){
    for (int i = 0; i < bomber_count; i++) {
        if (bombers[i].active) {
            // Check for a collision with the ammo
            for (int j = 0; j < ammo_count; j++) {
                bool collision_detected = false;
                for (int dx = -2; dx <= 15 && !collision_detected; dx++) {
                    for (int dy = -2; dy <= 2 && !collision_detected; dy++) {
                        if (ammos[j].y == bombers[i].y + dy && ammos[j].x == bombers[i].x + dx && ammos[j].active) {
                            // Decrease the hit points of the air mine
                            bombers[i].health--;

                            // Deactivate the ammo immediately when a collision happens
                            ammos[j].active = false;

                            // Set the flag to true to exit the loops
                            collision_detected = true;
                        }
                    }
                }
            }
            // If the air mine has no more hit points, clear it and deactivate it
            if (bombers[i].health <= 0) {
                clear_bomber(bombers[i].y, bombers[i].x);
                bombers[i].active = false;
            }
        }
    }
}
void ammocollisionwithfighter() {
    for (int i = 0; i < fighterCount; i++) {
        if (fighters[i].active) {
            // Check for a collision with the ammo
            for (int j = 0; j < ammo_count; j++) {
                bool collision_detected = false;
                for (int dx = -2; dx <= 26 && !collision_detected; dx++) {
                    for (int dy = -2; dy <= 2 && !collision_detected; dy++) {
                        if (ammos[j].y == fighters[i].y + dy && ammos[j].x == fighters[i].x + dx && ammos[j].active) {
                            // Decrease the hit points of the fighter
                            fighters[i].hit_points--;

                            // Deactivate the ammo immediately when a collision happens
                            ammos[j].active = false;

                            // Set the flag to true to exit the loops
                            collision_detected = true;
                        }
                    }
                }
            }
            // If the fighter has no more hit points, clear it and deactivate it
            if (fighters[i].hit_points <= 0) {
                clear_fighter(fighters[i].y, fighters[i].x);
                fighters[i].active = false;
            }
        }
    }
}
void ammocollisionwithhealer() {
    for (int i = 0; i < healerCount; i++) {
        if (healers[i].active) {
            // Check for a collision with the ammo
            for (int j = 0; j < ammo_count; j++) {
                bool collision_detected = false;
                for (int dx = -2; dx <= 26 && !collision_detected; dx++) {
                    for (int dy = -2; dy <= 2 && !collision_detected; dy++) {
                        if (ammos[j].y == healers[i].y + dy && ammos[j].x == healers[i].x + dx && ammos[j].active) {
                            // Decrease the hit points of the healer
                            healers[i].hit_points--;

                            // Deactivate the ammo immediately when a collision happens
                            ammos[j].active = false;

                            // Set the flag to true to exit the loops
                            collision_detected = true;
                        }
                    }
                }
            }
            // If the healer has no more hit points, draw ++ and deactivate it
            if (healers[i].hit_points <= 0) {
                healers[i].display_as_plus = true;
                healers[i].active = false;
            }
        } else if (healers[i].display_as_plus) {
            draw_plus(healers[i].y, healers[i].x+3);
        }
    }
}


void display_score(int score) {
    attron(COLOR_PAIR(5));
    mvprintw(0, 0, "------------------------------");
    mvprintw(2, 0, "------------------------------");
    attroff(COLOR_PAIR(5));
    attron(COLOR_PAIR(6));
    mvprintw(1, 2, "SCORE %d", score);
    attroff(COLOR_PAIR(6));
}

void display_health(int health, int max_x) {
    int healthBars = health / 10;
    attron(COLOR_PAIR(5));
    mvprintw(0, max_x - 30, "------------------------------");
    mvprintw(2, max_x - 30, "------------------------------");
    attroff(COLOR_PAIR(5));
    mvprintw(1, max_x - 30, "HEALTH :");
    attron(COLOR_PAIR(1));
    for (int i = 0; i < healthBars; i++) {
        mvprintw(1, max_x - 20 + i*2, "  ");
    }
    attroff(COLOR_PAIR(1));
}

void update_score(int *frame_count, int *score) {
    (*frame_count)++;
    if (*frame_count % 30 == 0) {
        (*score)++;
    }
    display_score(*score);
}

void displacement_controller(char c , WINDOW *win , int *y , int *x , int *counter ){
    time_t start_time = time(NULL);
    int new_y, new_x;
    int max_y, max_x;
    Ammo new_ammo;
    getmaxyx(win, max_y, max_x);
    int score = 0;
    int frame_count = 0;
    int airMineMoveCounter = 0;
    int bomberspawner = 0;
    int fighterspawner=0;
    int healerspawner=0;
    int health = 100; 
    nodelay(win, TRUE);
    while (1){
        c = getch();
        if (c == 'q' || c == 'Q') break;
        new_y = *y;
        new_x = *x;
        clear();
        if (c != ERR){
            handle_input(c, y, x, counter, win, max_y, max_x);
        }
        planeshape(*y, *x);
        handle_airmine(&airMineMoveCounter, y, x, win, max_y, max_x, score, &health , start_time);
        update_ammos(&frame_count);
        ammocollisonwithairmine();
        ammocollisonwithbomber();
        ammocollisionwithfighter();
        ammocollisionwithhealer();
        move_plus_down();
        check_plus_collisions(*x, *y, &health);
        update_score(&frame_count, &score);
        display_health(health, max_x);
        handle_bomber(&bomberspawner,x,y,&health);
        handle_fighter(&fighterspawner,x,y,&health);
        handle_healer(&healerspawner,x,y,&health);
        if (health <= 0){
            gameover_window(win, max_y, max_x, score, start_time);
            return ; 
        }
        // Refresh the window
        refresh();
        struct timespec ts;
        ts.tv_sec = 0;
        ts.tv_nsec = 50000000;
        nanosleep(&ts, NULL);

    }
    delwin(win);
    endwin();
}
int main() {
    // Initialize ncurses
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
    start_menu();
    // Start function code
    int counter = 1;
    char c ;
    start_color();
    init_pair(3,COLOR_RED,COLOR_WHITE);
    init_pair(1,COLOR_RED,COLOR_GREEN);
    init_pair(2,COLOR_RED,COLOR_RED);
    init_pair(4,COLOR_RED,COLOR_BLACK);
    init_pair(5,COLOR_WHITE,COLOR_WHITE);
    init_pair(6,COLOR_WHITE,COLOR_BLACK);
    init_pair(7,COLOR_WHITE,COLOR_YELLOW);
    init_pair(8,COLOR_GREEN,COLOR_BLACK);

    WINDOW *start;
    int rows, cols;
    getmaxyx(stdscr, rows, cols); // get the number of rows and columns
    int y = rows - 13; // start from the bottom of the screen
    int x = cols / 2 - 10; // start from the middle of the screen
    start = newwin(rows, cols, 0, 0); // create a new window with the maximum number of rows and columns
    wrefresh(start);
    planeshape(y,x);
    wrefresh(start);
    displacement_controller(c,start,&y,&x,&counter);

    // End ncurses
    endwin();

    return 0;
}