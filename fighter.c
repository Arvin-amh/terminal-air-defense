#include "globals.h"

void clear_fighter(int y, int x) {
    mvprintw(y, x, "     ");
    mvprintw(y+1, x, "     ");
    mvprintw(y+2, x, "     ");
}

void draw_fighter(int y, int x) {
    attron(COLOR_PAIR(4));
    mvprintw(y, x,   " /\\\\   //\\");
    mvprintw(y+1, x, " \\ \\   / /");
    mvprintw(y+2, x, "  \\||.||/");
    mvprintw(y+3, x, "   \\\\V// ");
    mvprintw(y+4, x, "    \\./");
    attroff(COLOR_PAIR(4));
}
void draw_fire(int y, int x) {
    attron(COLOR_PAIR(2));
    mvprintw(y, x, "|");
    attroff(COLOR_PAIR(2));
}
void drop_fire(int y, int x) {
    Fire new_fire;
    new_fire.y = y+4;
    new_fire.x = x+5;
    new_fire.active = true;

    fires[fire_count] = new_fire;
    fire_count++;
}
void update_fighter_position(Fighter *fighter) {
    if (fighter->active) {
        fighter->y += 1;
        if (rand() % 100 < FIRE_RATE) { 
            drop_fire(fighter->y, fighter->x);
        }
    }
}
void update_fire_position(Fire *fire) {
    if (fire->active) {
        fire->y++;
    }
}
void handle_fighter_spawn() {
    fighters[fighterCount].x = rand() % (SCREEN_WIDTH-20) + 5;
    fighters[fighterCount].y = 0;
    fighters[fighterCount].active = true;
    fighters[fighterCount].hit_points = FIGHTER_HEALTH; 
    fighterCount++;
}

void update_fighters_and_fires(int fighterspawner) {
    for (int i = 0; i < fighterCount; i++) {
        if (fighters[i].active) {
            draw_fighter(fighters[i].y, fighters[i].x);
        }
        if (fighterspawner % (10-FIGHTER_SPEED) == 0) {
            update_fighter_position(&fighters[i]);
        }    
    }

    for (int i = 0; i < fire_count; i++) {
        if (fires[i].active) 
            draw_fire(fires[i].y, fires[i].x);
        if (fighterspawner % (10-FIRE_SPEED) == 0) {
            update_fire_position(&fires[i]);
            update_fire_position(&fires[i]);
        }
    }
}
void check_fighter_collisions(int plane_x, int plane_y, int *plane_health) {
    for (int i = 0; i < fighterCount; i++) {
        if (fighters[i].active) {
            for (int j = 0; j < PLANE_WIDTH; j++) {
                for (int k = 0; k < PLANE_HEIGHT; k++) {
                    if (plane_x + j >= fighters[i].x -3 && plane_x + j <= fighters[i].x + 3 && plane_y + k == fighters[i].y + 3) {
                        (*plane_health) -= FIGHTER_DAMAGE;
                        fighters[i].active = false;
                        return ;
                    }
                }
            }
        }
    }
}
void check_fire_collisions(int plane_x, int plane_y, int *plane_health) {
    for (int i = 0; i < fire_count; i++) {
        if (fires[i].active) {
        for (int j = 0; j < PLANE_WIDTH; j++) {
            for (int k = 0; k < PLANE_HEIGHT; k++) {
                    if (plane_x + j == fires[i].x && plane_y + k == fires[i].y) {
                        (*plane_health) -= FIRE_DAMAGE;
                        fires[i].active = false;
                    }
                }
            }   
        }
    }
}
void ammocollisionwithfighter() {
    for (int i = 0; i < fighterCount; i++) {
        if (fighters[i].active) {
            for (int j = 0; j < ammo_count; j++) {
                bool collision_detected = false;
                for (int dx = -2; dx <= 10 && !collision_detected; dx++) {
                    for (int dy = -2; dy <= 2 && !collision_detected; dy++) {
                        if (ammos[j].y == fighters[i].y + dy && ammos[j].x == fighters[i].x + dx && ammos[j].active) {
                            fighters[i].hit_points--;
                            ammos[j].active = false;
                            collision_detected = true;
                        }
                    }
                }
            }
            if (fighters[i].hit_points <= 0) {
                clear_fighter(fighters[i].y, fighters[i].x);
                fighters[i].active = false;
            }
        }
    }
}

void handle_fighter(int *fighterspawner ,int *x,int *y, int *health){
    if (*fighterspawner % FIGHTER_SPAWN_SPEED == 0)
        handle_fighter_spawn();
    update_fighters_and_fires(*fighterspawner);
    check_fighter_collisions(*x, *y, health);
    check_fire_collisions(*x, *y, health);
    ammocollisionwithfighter();
    (*fighterspawner)++;
}
