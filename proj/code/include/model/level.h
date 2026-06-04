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
} LevelState;

void draw_level(LevelOption selected, int mouse_x, int mouse_y);

LevelState* (get_level_state)();
LevelOption (level_get_selected)();

// void (level_move_up)();
// void (level_move_down)();

#endif /* _LCOM_LEVEL_H */
