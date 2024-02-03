#include "input.h"
#include "plane.h"

void create_window (WINDOW *win){
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    win = newwin(rows, cols, 0, 0); // create a new window with the maximum number of rows and columns
    refresh();
}
void update_plane_shape(int *counter, WINDOW *win, int *y, int *x) {
    if (*counter %2 == 0){
        create_window(win);
        planeshape(*y,*x);
    }
    else if (*counter %2 == 1){
        create_window(win);
        planeshape2(*y,*x);
    }
    (*counter)++;
}
void update_plane_shape2(int *counter, WINDOW *win, int *y, int *x) {
    if (*counter %2 == 0){
        create_window(win);
        planeshape(*y,*x);
    }
    if (*counter %2 == 1){
        create_window(win);
        planeshape3(*y,*x);
    }
    (*counter)++;
}
void move_up(int *counter, WINDOW *win, int *y, int *x) {
    if (*y-2 < 1) // check upper boundary
        return;
    *y -= 2;
    update_plane_shape(counter, win, y, x);
}

void move_down(int *counter,int max_y, WINDOW *win, int *y, int *x) {
    if (*y+2> max_y - 10) // check lower boundary
        return;
    *y += 2;
    update_plane_shape2(counter, win, y, x);
}

void move_left(WINDOW *win, int *y, int *x) {
    if (*x-3 < 1) // check left boundary
        return;
    *x -= 3;
    create_window(win);
    planeshape(*y, *x);
}

void move_right(int max_x, WINDOW *win, int *y, int *x) {
    if (*x+3 > max_x - 15) // check right boundary
        return;
    *x +=3;
    create_window(win);
    planeshape(*y, *x);
}
void fire_ammo(int *y, int *x) {
    Ammo new_ammo;
    new_ammo.y = *y;
    new_ammo.x = *x + 6; // left side ammo
    ammos[ammo_count] = new_ammo;
    ammos[ammo_count].active = true;
    ammo_count++;

    new_ammo.x = *x + 10; //    right side ammo
    ammos[ammo_count] = new_ammo;
    ammos[ammo_count].active = true;
    ammo_count++;
}

void handle_input(char c, int *y, int *x, int *counter, WINDOW *win, int max_y, int max_x) {
    switch (c) {
        case 'w':
        case 'W':
            move_up(counter, win, y, x);
            break;
        case 's':
        case 'S':
            move_down(counter,max_y, win, y, x);
            break;
        case 'a':
        case 'A':
            move_left(win, y, x);
            break;
        case 'd':
        case 'D':
            move_right(max_x, win, y, x);
            break;
        case ' ':
            fire_ammo(y, x);
            break;
    }
}
