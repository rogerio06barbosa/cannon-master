#ifndef _LCOM_LEVEL_H_
#define _LCOM_LEVEL_H_

#include <lcom/lcf.h>

#include "graphics.h"

typedef enum {
    LEVEL_HOME = 0,
    // MENU_EXIT,
    // MENU_CONTROLS,
    // MENU_OPTION_COUNT
} LevelOption;

typedef enum {
    TARGET_NORMAL,
    TARGET_WALKER,
    TARGET_HEAVY
} TargetType;

typedef struct {
    LevelOption selected;
    int time_left;
    int score;
    int score_opp;
    double cannon_angle;
    double cannon_angle_opp;
    int is_multiplayer; 
    int player_id;
    int level;
} LevelState;

LevelState* (get_level_state)();
LevelOption (level_get_selected)();

int (get_level_time)();

#define MAX_TARGETS 10

typedef struct {
    double x;
    double y;
    int width;
    int height;
    double spawn_time;    
    double dispawn_time;  
    double time_left;
    double vx;
    double vy;
    double speed;     
    int active;
    int hit;
    int anim_ticks;
    animated_sprite_t anim; 
    TargetType type;
    int hp;
    int flash_ticks;
} Target;

Target* (get_targets)();
void (set_target_spawn_time)(double seconds);
void (set_target_dispawn_time)(double seconds);
void (set_target_speed)(double speed);
double (get_target_spawn_time)();
double (get_target_dispawn_time)();
double (get_target_speed)();

#define MAX_BULLETS 5

typedef struct {
    double max_distance;
    double traveled_distance;
    double x, y;            
    double vx, vy;          
    int active;            
    int anim_ticks;   
    int is_local;      
    animated_sprite_t anim; 
} Bullet;

Bullet* (get_bullets)();

void (draw_level)(LevelOption selected, int mouse_x, int mouse_y);
void (draw_targets)();
void (draw_bullets)();

#endif /* _LCOM_LEVEL_H */
