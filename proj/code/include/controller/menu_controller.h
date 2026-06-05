#ifndef _LCOM_MENU_CONTROLLER_H_
#define _LCOM_MENU_CONTROLLER_H_

#include <lcom/lcf.h>
#include <string.h>

#include "model/menu.h"

void (menu_move_up)();
void (menu_move_down)();
void (menu_select_option)(void *gs);

#endif /* _LCOM_MENU_CONTROLLER_H */
