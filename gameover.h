#ifndef GAMEOVER_H
#define GAMEOVER_H

#include <ncurses.h>
#include <time.h>

void gameover_window(WINDOW *win, int max_y, int max_x, int score, time_t start_time);

#endif