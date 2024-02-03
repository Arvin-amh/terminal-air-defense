#ifndef GLOBALS_H
#define GLOBALS_H

#include <stdbool.h>
#include <time.h>
#include <stdlib.h>
#include <ncurses.h>

#define SCREEN_WIDTH 200 
#define MAX_AIR_MINES 1000 
#define PLANE_WIDTH 15 
#define PLANE_HEIGHT 10 
#define MAX_AMMO 1000 
#define AMMO_SPEED 1 
#define MAX_BOMBERS 1000
#define MAX_FIGHTERS 1000 
#define MAX_HEALERS 1000  
#define MAX_FIRES 10000
#define MAX_DRONES 100
#define MAX_BOMBS 1000 



extern int AIR_MINE_SPEED;
extern int BOMBER_SPEED;
extern int FIGHTER_SPEED;
extern int HEALER_SPEED;
extern int DRONE_SPEED;
extern int AIR_MINE_SPAWN_SPEED ;
extern int BOMB_SPEED ;
extern int BOMBER_HEALTH ;
extern int BOMBER_SPAWN_SPEED;
extern int FIRE_SPEED;
extern int FIGHTER_SPAWN_SPEED ;//(0to100 --> ziad be kam)
extern int FIRE_RATE ; //(0to100 -->kam be ziad )
extern int HEALER_SPAWN_SPEED ;
extern int DRONE_SPAWN_SPEED ; //ziad be kam

extern int BOMBER_HEALTH ;
extern int HEALER_HEALTH ;
extern int DRONE_HEALTH ;
extern int FIGHTER_HEALTH ;
extern int AIR_MINE_HEALTH ;

extern int AIRMINE_DAMAGE ;
extern int FIGHTER_DAMAGE ;
extern int DRONE_DAMAGE ;
extern int HEALER_DAMAGE ;
extern int BOMB_DAMAGE ; 
extern int BOMBER_DAMAGE;
extern int FIRE_DAMAGE ;
extern int score ;


extern int diff; 

typedef struct {
    int y, x;
    bool active;
} Ammo;
typedef struct {
    int x, y;
    int prev_x, prev_y;
    bool active;
    int hit_points;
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
typedef struct {
    int x, y;
    int hit_points;
    bool active;
} Drone;
extern Ammo ammos[];
extern int ammo_count;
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
extern Drone drones[MAX_DRONES];
extern int droneCount;
extern int diff;

#endif