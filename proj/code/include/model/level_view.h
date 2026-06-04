#ifndef _LCOM_LEVEL_VIEW_H_
#define _LCOM_LEVEL_VIEW_H_

#include <lcom/lcf.h>

#include "graphics.h"
#include "model/level.h"

void (draw_level)(LevelOption selected, int mouse_x, int mouse_y);
void (draw_targets)();
void (draw_bullets)();

#endif /* _LCOM_LEVEL_VIEW_H */
