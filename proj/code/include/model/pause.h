#ifndef _LCOM_PAUSE_H_
#define _LCOM_PAUSE_H_

#include <lcom/lcf.h>
#include <string.h>

#include "graphics.h"
#include "utils.h"

typedef enum {
    PAUSE_CONTINUE = 0,
    PAUSE_MENU,
    PAUSE_OPTION_COUNT
} PauseOption;

PauseOption pause_get_selected();
void pause_set_selected(PauseOption opt);

void draw_pause(PauseOption selected);

#endif
