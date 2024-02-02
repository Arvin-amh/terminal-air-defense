#include "globals.h"

void draw_plus(int y, int x) {
    mvwprintw(stdscr, y - 1, x, "   ");
    mvwprintw(stdscr, y, x, "   ");
    mvwprintw(stdscr, y + 1, x, "   ");
    mvwprintw(stdscr, y, x, " ");
    attron(COLOR_PAIR(1));
    mvwprintw(stdscr, y, x+1, " ");
    attroff(COLOR_PAIR(1));
    mvwprintw(stdscr, y, x+2, " ");
    attron(COLOR_PAIR(1));
    mvwprintw(stdscr, y+1, x, "   ");
    attroff(COLOR_PAIR(1));
    mvwprintw(stdscr, y+2, x, " ");
    attron(COLOR_PAIR(1));
    mvwprintw(stdscr, y+2, x+1, " ");
    attroff(COLOR_PAIR(1));
    mvwprintw(stdscr, y+2, x+2, " ");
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
    attron(COLOR_PAIR(11));
    mvprintw(y, x,   "_________");
    mvprintw(y+1, x, "  ,-'-.____()");
    mvprintw(y+2, x, " (__+__.--\"\"\"");
    mvprintw(y+3, x, " -'--'-");
    attroff(COLOR_PAIR(11));
}

void update_healer_position(Healer *healer) {
    if (healer->active) {
        healer->y += 1;
    }
}

void handle_healer_spawn() {
    healers[healerCount].x = rand() % (SCREEN_WIDTH-20) + 5;
    healers[healerCount].y = -10;
    healers[healerCount].hit_points = HEALER_HEALTH; 
    healers[healerCount].active = true;
    healers[healerCount].display_as_plus = false ;
    healerCount++;
}

void update_healers(int healerspawner) {
    for (int i = 0; i < healerCount; i++) {
        if (healers[i].active) {
            draw_healer(healers[i].y, healers[i].x);
        }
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
                    if (plane_x + j >= healers[i].x && plane_x + j <= healers[i].x + 10 && plane_y + k == healers[i].y +3 ) {
                        (*plane_health) -= HEALER_DAMAGE;
                        healers[i].active = false;
                        return ;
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
                    if (plane_x + j >= healers[i].x && plane_x + j <= healers[i].x + 2 && plane_y + k >= healers[i].y && plane_y + k <= healers[i].y + 2 ){
                        if ((*plane_health) < 100)
                            (*plane_health) += 10; // increase health by 10
                        healers[i].display_as_plus = false; // remove the ++
                    }
                }
            }
        }
    }
}

void ammocollisionwithhealer() {
    for (int i = 0; i < healerCount; i++) {
        if (healers[i].active) {
            for (int j = 0; j < ammo_count; j++) {
                bool collision_detected = false;
                for (int dx = -2; dx <= 12 && !collision_detected; dx++) {
                    for (int dy = -2; dy <= 2 && !collision_detected; dy++) {
                        if (ammos[j].y == healers[i].y + dy && ammos[j].x == healers[i].x + dx && ammos[j].active) {
                            healers[i].hit_points--;
                            ammos[j].active = false;
                            collision_detected = true;
                        }
                    }
                }
            }
            if (healers[i].hit_points <= 0) {
                healers[i].display_as_plus = true;
                healers[i].active = false;
            }
        } 
        else if (healers[i].display_as_plus) {
            draw_plus(healers[i].y, healers[i].x+3);
        }
    }
}

void handle_healer(int *healerspawner,int *x,int *y, int *health){
    if (*healerspawner % HEALER_SPAWN_SPEED == 0)
        handle_healer_spawn();
    update_healers(*healerspawner);
    move_plus_down();
    check_plus_collisions(*x, *y, health);
    check_healer_collisions(*x, *y, health);
    ammocollisionwithhealer();
    (*healerspawner)++;
}
