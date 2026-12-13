
#include "input.h"
#include "plane.h"
#include "globals.h"
#include "mine.h"
#include "gameover.h"
#include "menu.h"
#include "bomber.h"
#include "fighter.h"
#include "healer.h"
#include "drone.h"
#include "ammo.h"

#include <ncurses.h>    
#include <menu.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>

Ammo ammos[MAX_AMMO];
int ammo_count = 0;
AirMine airMines[MAX_AIR_MINES];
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
Drone drones[MAX_DRONES];
int droneCount = 0;

// 0to9 kam be ziad
int AIR_MINE_SPEED = 3; 
int BOMBER_SPEED = 2;
int FIGHTER_SPEED = 7;
int HEALER_SPEED = 7;
int DRONE_SPEED = 5;
int BOMB_SPEED=1 ;
int FIRE_SPEED = 9;

int BOMBER_HEALTH=4 ;
int HEALER_HEALTH=3 ;
int DRONE_HEALTH=3 ;
int AIR_MINE_HEALTH=5 ;
int FIGHTER_HEALTH=5 ;

int AIRMINE_DAMAGE = 10 ;
int FIGHTER_DAMAGE = 10 ;
int DRONE_DAMAGE = 10 ;
int HEALER_DAMAGE = 10 ;
int BOMB_DAMAGE = 20 ; 
int BOMBER_DAMAGE = 10 ;
int FIRE_DAMAGE = 5 ;


int AIR_MINE_SPAWN_SPEED ;
int BOMBER_SPAWN_SPEED ;
int FIGHTER_SPAWN_SPEED ;//(0to100 --> ziad be kam)
int HEALER_SPAWN_SPEED;
int DRONE_SPAWN_SPEED ; //ziad be kam
int FIRE_RATE =10; //(0to100 -->kam be ziad )
int diff = 1;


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
    attron(COLOR_PAIR(2));
    for (int i = 0; i < 10-healthBars; i++) {
        mvprintw(1, max_x -20 + healthBars*2 + i*2, "  ");
    }
    attroff(COLOR_PAIR(2));
}

void update_score(int *frame_count, int *score) {
    if (*frame_count % 5 == 0) {
        (*score)++;
    }
    display_score(*score);
}

void difficulty(int diff){
    if (diff == 1) {
        // Easy
        // (ziad be kam)
        AIR_MINE_SPEED = 2;
        BOMBER_SPEED = 4;
        FIGHTER_SPEED = 6;
        HEALER_SPEED = 4;
        DRONE_SPEED = 7;
        
        //( ziad be kam)
        AIR_MINE_SPAWN_SPEED=100 ;
        BOMBER_SPAWN_SPEED =100;
        FIGHTER_SPAWN_SPEED =40 ;
        HEALER_SPAWN_SPEED=70;
        DRONE_SPAWN_SPEED =60;
        
    } else if (diff == 2) {
        // Medium
        AIR_MINE_SPEED = 5;
        BOMBER_SPEED = 3;
        FIGHTER_SPEED = 7;
        HEALER_SPEED = 7;
        DRONE_SPEED = 8;

        //(ziad be kam)
        AIR_MINE_SPAWN_SPEED=100 ;
        BOMBER_SPAWN_SPEED =100;
        FIGHTER_SPAWN_SPEED =40;
        HEALER_SPAWN_SPEED=70;
        DRONE_SPAWN_SPEED =50;
        
    } else if (diff == 3) {
        // Hard
        AIR_MINE_SPEED = 9;
        BOMBER_SPEED = 1;
        FIGHTER_SPEED = 8;
        HEALER_SPEED = 8;
        DRONE_SPEED = 9;

        //( ziad be kam)
        AIR_MINE_SPAWN_SPEED=100 ;
        BOMBER_SPAWN_SPEED =100;
        FIGHTER_SPAWN_SPEED =40 ;//(0to100 --> ziad be kam)
        HEALER_SPAWN_SPEED=70;
        DRONE_SPAWN_SPEED =40;
    }
}

void mainloop(char c , WINDOW *win , int *y , int *x , int *counter ){

    difficulty(diff);
    srand(time(NULL));
    time_t start_time = time(NULL);
    int max_y, max_x;
    getmaxyx(win, max_y, max_x);

    int score = 0;
    int health = 100;

    int frame_count = 0;
    int airMineSpawner = 0;
    int bomberspawner = 0;
    int fighterspawner=0;
    int healerspawner=0;
    int dronespawner=0 ;
    int reminder =0;
    nodelay(win, TRUE);
    while (1){
        c = getch();
        handle_input(c, y, x, counter, win, max_y, max_x);
        planeshape(*y, *x);
        update_ammos(&frame_count);
        update_score(&frame_count, &score);
        display_health(health, max_x);
        handle_airmine(&airMineSpawner, x, y, &health, &score);
        //handle_fighter(&fighterspawner,x,y,&health);
        handle_drone(&dronespawner,x,y,&health);
        if (score>=50)
            handle_bomber(&bomberspawner,x,y,&health);
        if (score>=100)
            handle_fighter(&fighterspawner,x,y,&health);
        if (score>=150)
            handle_healer(&healerspawner,x,y,&health);
        if (score>=200)
            handle_drone(&dronespawner,x,y,&health);
        if (score>=250){
            reminder = (score-200) / 50 ;
            if (reminder %4 == 0)
                handle_airmine(&airMineSpawner, x, y, &health, &score);
            if (reminder %4 == 1)
                handle_bomber(&bomberspawner,x,y,&health);
            if (reminder %4 == 2){
                handle_fighter(&fighterspawner,x,y,&health);
                handle_healer(&healerspawner,x,y,&health);
            }
            if (reminder %4 == 3)
                handle_drone(&dronespawner,x,y,&health);

        }

        if (health <= 0){
            gameover_window(win, max_y, max_x, score, start_time);
            return ; 
        }


        refresh();
        usleep(50000);
        clear();
        frame_count++;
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

    start_color();
    init_pair(3,COLOR_RED,COLOR_WHITE);
    init_pair(1,COLOR_RED,COLOR_GREEN);
    init_pair(2,COLOR_RED,COLOR_RED);
    init_pair(4,COLOR_RED,COLOR_BLACK);
    init_pair(5,COLOR_WHITE,COLOR_WHITE);
    init_pair(6,COLOR_WHITE,COLOR_BLACK);
    init_pair(7,COLOR_WHITE,COLOR_YELLOW);
    init_pair(8,COLOR_GREEN,COLOR_BLACK);
    init_pair(9,COLOR_YELLOW,COLOR_BLACK); 
    init_pair(11,COLOR_CYAN,COLOR_BLACK);
    init_pair(12, COLOR_WHITE, COLOR_BLACK);

    start_menu(); 
    WINDOW *start;
    int rows, cols;
    repeat :
    getmaxyx(stdscr, rows, cols);
    int y = rows - 13;
    int x = cols / 2 - 10; 
    start = newwin(rows, cols, 0, 0);
    int counter = 1;
    char c = '\0';
    mainloop(c,start,&y,&x,&counter);
    goto repeat ;
    endwin();
    return 0;
}