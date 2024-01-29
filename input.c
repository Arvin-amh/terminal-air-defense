#include "input.h"
#include "plane.h"

void create_window (WINDOW *win){
    int rows, cols;
    getmaxyx(stdscr, rows, cols); // get the number of rows and columns
    win = newwin(rows, cols, 0, 0); // create a new window with the maximum number of rows and columns
    refresh();
}
void update_plane_shape(int *counter, WINDOW *win, int *y, int *x) {
    if (*counter %2 == 0){
        create_window(win);
        planeshape(*y,*x);
    }
    if (*counter %2 == 1){
        create_window(win);
        planeshape2(*y,*x);
    }
    (*counter)++;
}
void move_up(int *new_y, int *counter, WINDOW *win, int *y, int *x) {
    *new_y -= 2;
    if (*new_y < 1) // check upper boundary
        return;
    *y = *new_y;
    update_plane_shape(counter, win, y, x);
}

void move_down(int *new_y, int max_y, WINDOW *win, int *y, int *x) {
    *new_y += 2;
    if (*new_y > max_y - 10) // check lower boundary
        return;
    *y = *new_y;
    create_window(win);
    planeshape(*y, *x);
}

void move_left(int *new_x, WINDOW *win, int *y, int *x) {
    *new_x -= 3;
    if (*new_x < 1) // check left boundary
        return;
    *x = *new_x;
    create_window(win);
    planeshape(*y, *x);
}

void move_right(int *new_x, int max_x, WINDOW *win, int *y, int *x) {
    *new_x += 3;
    if (*new_x > max_x - 15) // check right boundary
        return;
    *x = *new_x;
    create_window(win);
    planeshape(*y, *x);
}
void fire_ammo(int *y, int *x) {
    Ammo new_ammo;
    // Create a new ammo at the plane's current position
    new_ammo.y = *y;
    new_ammo.x = *x + 6; // Adjust the x position to align with the plane's center

    // Add the new ammo to the list
    ammos[ammo_count] = new_ammo;
    ammos[ammo_count].active = true;
    ammo_count++;

    // Create another ammo at the plane's current position
    new_ammo.x = *x + 10; // Adjust the x position to align with the plane's right side
    ammos[ammo_count] = new_ammo;
    ammos[ammo_count].active = true;
    ammo_count++;
}

void handle_input(char c, int *y, int *x, int *counter, WINDOW *win, int max_y, int max_x) {
    int new_y = *y;
    int new_x = *x;
    switch (c) {
        case 'w':
        case 'W':
            move_up(&new_y, counter, win, y, x);
            break;
        case 's':
        case 'S':
            move_down(&new_y, max_y, win, y, x);
            break;
        case 'a':
        case 'A':
            move_left(&new_x, win, y, x);
            break;
        case 'd':
        case 'D':
            move_right(&new_x, max_x, win, y, x);
            break;
        case ' ':
            fire_ammo(y, x);
            break;
    }
}
