#ifndef GLOBALS_H
#define GLOBALS_H

#include <stdbool.h>


#define MINE_SPAWN_CHANCE 3  // 5% chance to spawn a mine in each frame
#define SCREEN_WIDTH 200  // game screen is 80 units wide
#define MAX_AIR_MINES 3000  // maximum number of air mines
#define AIR_MINE_MOVE_DELAY 3  // move the air mines every 3 frame
#define PLANE_WIDTH 15
#define PLANE_HEIGHT 10
#define AMMO_SPEED 1  // move the ammo every 2 frames
#define BOMBER_SPEED 2
#define BOMB_SPEED 1
#define BOMBER_HEALTH 3
#define MAX_BOMBERS 1000
#define MAX_BOMBS 1000
#define BOMBER_SPAWN_SPEED 100

#define MAX_FIGHTERS 1000
#define MAX_FIRES 10000
#define FIGHTER_SPEED 7
#define FIRE_SPEED 9
#define FIGHTER_SPAWN_SPEED 40 //(0to100 --> ziad be kam)
#define FIRE_RATE 10 //(0to100 -->kam be ziad )

#define MAX_HEALERS 1000
#define HEALER_SPAWN_SPEED 70
#define HEALER_SPEED 7

typedef struct {
    int x, y;
    int prev_x, prev_y;
    bool active;
    int hit_points; // New variable
} AirMine;
typedef struct {
    int x, y;
    bool active;
} Bomb;
typedef struct {
    int x, y;
    int health;
    bool active;
} Bomber;
typedef struct {
    int x, y, prev_x, prev_y;
    bool active;
    int hit_points;
} Fighter;

typedef struct {
    int x, y;
    bool active;
} Fire;
typedef struct {
    int x, y;
    int health;
    bool active;
    int hit_points;
    bool display_as_plus ;
} Healer;

extern AirMine airMines[MAX_AIR_MINES];
extern int airMineCount;
extern Bomber bombers[MAX_BOMBERS] ;
extern Bomb bombs [MAX_BOMBS];
extern int bomber_count ;
extern int bomb_count ;
extern Fighter fighters[MAX_FIGHTERS];
extern int fighterCount ;
extern int fire_count ;
extern Fire fires[MAX_FIRES];
extern Healer healers[MAX_HEALERS];
extern int healerCount ;


#endif