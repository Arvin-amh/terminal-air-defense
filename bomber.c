#include "globals.h"

void draw_bomber(int y, int x) {
    attron(COLOR_PAIR(4));
    mvprintw(y, x,   "      __|__");
    mvprintw(y+1, x, "*---o--(_)--o---*");
    attroff(COLOR_PAIR(4));
}
void clear_bomber(int y, int x) {
    mvprintw(y, x,   "              ");
    mvprintw(y+1, x, "                  ");
}
void draw_bomb(int y, int x) {
    attron(COLOR_PAIR(9));
    mvprintw(y, x, " ,-");
    mvprintw(y+1, x, "(_)");
    attroff(COLOR_PAIR(9));
}
void drop_bomb(int y, int x) {
    Bomb new_bomb;
    new_bomb.y = y;
    new_bomb.x = x+6;
    new_bomb.active = true;

    bombs[bomb_count] = new_bomb;
    bomb_count++;
}
void update_bomber_position(Bomber *bomber) {
    if (bomber->active) {
        bomber->x--;
        if (rand() % 100 < 20) {
            bomber->y += 1;
        }
        if (rand() % 100 < 10) { // 10% chance to drop a bomb
            drop_bomb(bomber->y, bomber->x);
        }
    }
}
void update_bomb_position(Bomb *bomb) {
    if (bomb->active) {
        bomb->y++;
    }
}
void update_bombers_and_bombs(int bomberspawner) {
    for (int i = 0; i < bomber_count; i++) {
        if (bombers[i].active) {
            draw_bomber(bombers[i].y, bombers[i].x);
        }
        if (bomberspawner % BOMBER_SPEED == 0) {
            update_bomber_position(&bombers[i]);
        }
    }
    for (int i = 0; i < bomb_count; i++) {
        if (bombs[i].active) {
            draw_bomb(bombs[i].y, bombs[i].x);
        }
        if (bomberspawner % BOMB_SPEED == 0) {
            update_bomb_position(&bombs[i]);
        }
    }
}

void spawn_bomber() {
    if (bomber_count < MAX_BOMBERS) {
        Bomber new_bomber;
        new_bomber.x = SCREEN_WIDTH - 1; 
        new_bomber.y = rand() % 20 ; 
        new_bomber.health = BOMBER_HEALTH; 
        new_bomber.active = true;
        bombers[bomber_count] = new_bomber;
        bomber_count++;
    }
}
void check_bomber_collisions(int plane_x, int plane_y, int *plane_health) {
    for (int i = 0; i < bomber_count; i++) {
        if (bombers[i].active) {
        for (int j = 0; j < PLANE_WIDTH; j++) {
            for (int k = 0; k < PLANE_HEIGHT; k++) {
                    if (plane_x + j >= bombers[i].x && plane_x + j <= bombers[i].x +15 && plane_y + k == bombers[i].y) {
                        (*plane_health) -= BOMBER_DAMAGE ;
                        bombers[i].active = false; 
                        return ;
                    }
                }
            }
        }
    }
}
void check_bomb_collisions(int plane_x, int plane_y, int *plane_health) {
    for (int i = 0; i < bomb_count; i++) {
        if (bombs[i].active) {
        for (int j = 0; j < PLANE_WIDTH; j++) {
            for (int k = 0; k < PLANE_HEIGHT; k++) {
                    if (plane_x + j == bombs[i].x && plane_y + k == bombs[i].y) {
                        (*plane_health) -= BOMB_DAMAGE ; 
                        bombs[i].active = false; 
                        return ;
                    }
                }
            }   
        }
    }
}
void ammocollisonwithbomber(){
    for (int i = 0; i < bomber_count; i++) {
        if (bombers[i].active) {
            for (int j = 0; j < ammo_count; j++) {
                bool collision_detected = false;
                for (int dx = -2; dx <= 15 && !collision_detected; dx++) {
                    for (int dy = -2; dy <= 2 && !collision_detected; dy++) {
                        if (ammos[j].y == bombers[i].y + dy && ammos[j].x == bombers[i].x + dx && ammos[j].active) {
                            bombers[i].health--;
                            ammos[j].active = false;
                            collision_detected = true;
                        }
                    }
                }
            }
            if (bombers[i].health <= 0) {
                clear_bomber(bombers[i].y, bombers[i].x);
                bombers[i].active = false;
            }
        }
    }
}
void handle_bomber(int *bomberspawner ,int *x,int *y, int *health){
        if (*bomberspawner % BOMBER_SPAWN_SPEED == 0)
            spawn_bomber();
        update_bombers_and_bombs(*bomberspawner);
        check_bomber_collisions(*x, *y, health);
        check_bomb_collisions(*x, *y, health);
        ammocollisonwithbomber();
        (*bomberspawner)++;
}