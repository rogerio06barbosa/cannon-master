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
void (draw_level)(LevelOption selected, int mouse_x, int mouse_y);

#endif /* _LCOM_LEVEL_H */
