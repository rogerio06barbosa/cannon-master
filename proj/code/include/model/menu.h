#ifndef _LCOM_MENU_H_
#define _LCOM_MENU_H_

#include <lcom/lcf.h>
#include <string.h>

#include "graphics.h"
#include "utils.h"

typedef enum {
    MENU_START = 0,
    MENU_CONTROLS,
    MENU_EXIT,
} MenuOption;

typedef enum {
    SUBMENU_MAIN,
    SUBMENU_CONTROLS,
    SUBMENU_PLAY,
    SUBMENU_SOLO,
    SUBMENU_WAIT_OPPONENT
} SubMenu;

typedef struct {
    SubMenu current_submenu;
    int selected;
} MenuState;

MenuState* (get_menu_state)();

void draw_menu();
void draw_menu_option(const char* text, uint16_t y, bool selected);

#endif /* _LCOM_MENU_H */
