#ifndef _LCOM_LEVEL_H_
#define _LCOM_LEVEL_H_

#include <lcom/lcf.h>
#include <string.h>

#include "graphics.h"
#include "utils.h"

typedef enum {
    LEVEL_HOME = 0,
    // MENU_EXIT,
    // MENU_CONTROLS,
    // MENU_OPTION_COUNT
} LevelOption;

typedef struct {
    LevelOption selected;
    int time_left;
    double cannon_angle; 
} LevelState;

void draw_level(LevelOption selected, int mouse_x, int mouse_y);

LevelState* (get_level_state)();
LevelOption (level_get_selected)();

void (reset_level_time)();
void (decrement_level_time)();
int (get_level_time)();

#define MAX_TARGETS 10

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int spawn_time;    
    int dispawn_time;  
    int time_left;
    int vx;
    int vy;
    int speed;     
    bool active;
} Target;

Target* (get_targets)();
void (reset_targets)();
void (update_targets)();
void (draw_targets)();
void (set_target_spawn_time)(int seconds);
void (set_target_dispawn_time)(int seconds);
void (set_target_speed)(int speed);
int (get_target_spawn_time)();
int (get_target_dispawn_time)();
int (get_target_speed)();

// void (level_move_up)();
// void (level_move_down)();

#endif /* _LCOM_LEVEL_H */
