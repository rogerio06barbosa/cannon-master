#ifndef _LCOM_MENU_H_
#define _LCOM_MENU_H_

#include <lcom/lcf.h>
#include <string.h>

#include "graphics.h"
#include "utils.h"

typedef enum {
    MENU_PLAY = 0,
    MENU_EXIT,
    MENU_CONTROLS,
    MENU_OPTION_COUNT
} MenuOption;

void draw_menu(MenuOption selected);

typedef struct {
    MenuOption selected;
} MenuState;

MenuState* (get_menu_state)();
void (menu_move_up)();
void (menu_move_down)();
MenuOption (menu_get_selected)();

void draw_menu();

#endif /* _LCOM_MENU_H */
