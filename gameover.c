#include <ncurses.h>
#include <time.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include "globals.h"
#include "gameover.h"
#include "menu.h"
void reset_game() {
    ammo_count = 0;
    bomber_count = 0;
    bomb_count = 0;
    airMineCount = 0;
    fighterCount = 0;
    fire_count = 0;
    healerCount = 0;
    droneCount = 0;

    for (int i = 0; i < MAX_AMMO; i++) {
        ammos[i].active = false;
    }
    for (int i = 0; i < MAX_AIR_MINES; i++) {
        airMines[i].active = false;
    }
    for (int i = 0; i < MAX_BOMBERS; i++) {
        bombers[i].active = false;
    }
    for (int i = 0; i < MAX_BOMBS; i++) {
        bombs[i].active = false;
    }
    for (int i = 0; i < MAX_FIGHTERS; i++) {
        fighters[i].active = false;
    }
    for (int i = 0; i < MAX_FIRES; i++) {
        fires[i].active = false;
    }
    for (int i = 0; i < MAX_HEALERS; i++) {
        healers[i].active = false;
    }
    for (int i = 0; i < MAX_DRONES; i++) {
        drones[i].active = false;
    }
}
void gameover_window(WINDOW *win, int max_y, int max_x, int score, time_t start_time){
    start_color();
    init_pair(4,COLOR_RED,COLOR_BLACK);
    time_t end_time = time(NULL);
    double duration = difftime(end_time, start_time);
    WINDOW *end_win = newwin(max_y, max_x, 0, 0);
    keypad(end_win, TRUE);

    wattron(end_win, COLOR_PAIR(4));
    mvwprintw(end_win, max_y / 2 - 10, (max_x - 40) / 2, " __   _____  _   _   _    ___  ___ ___ ");
    mvwprintw(end_win, max_y / 2 - 9, (max_x - 40) / 2, " \\ \\ / / _ \\| | | | | |  / _ \\/ __| __|");
    mvwprintw(end_win, max_y / 2 -8, (max_x - 40) / 2, "  \\ V / (_) | |_| | | |_| (_) \\__ \\ _| ");
    mvwprintw(end_win, max_y / 2 -7, (max_x - 40) / 2, "   |_| \\___/ \\___/  |____\\___/|___/___|");
    wattron(end_win, COLOR_PAIR(8));

    char score_message[50];
    sprintf(score_message, "SCORE : %d", score);
    mvwprintw(end_win, max_y / 2 + 1, (max_x - strlen(score_message)) / 2, score_message);
    char player_name[50];
    mvwprintw(end_win, max_y / 2 + 5, (max_x - strlen("ENTER YOU NAME")) / 2, "ENTER YOU NAME");
    echo();
    wmove(end_win, max_y / 2 + 7, (max_x - strlen("ENTER YOU NAME")) / 2 + 4);
    wgetnstr(end_win, player_name, 49); 
    FILE *file = fopen("records.txt", "a");
    fprintf(file, "Player: %s \nScore: %d \nStart time: %sGame duration: %.2f seconds\n\n-------------------\n", player_name, score, ctime(&start_time), duration);
    fclose(file);


    reset_game();
    start_menu();
    refresh();
    usleep(1000000);
    delwin(win);
    endwin();
    return;
}

