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
    SUBMENU_SOLO
} SubMenu;

typedef struct {
    SubMenu current_submenu;
    int selected;
} MenuState;

MenuState* (get_menu_state)();
void (menu_move_up)();
void (menu_move_down)();
void (menu_select_option)(void *gs);

void draw_menu();
void draw_menu_option(const char* text, uint16_t y, bool selected, uint16_t selected_color, uint16_t unselected_color);
void draw_menu_option_small(const char* text, uint16_t y, bool selected, uint16_t selected_color, uint16_t unselected_color);

#endif /* _LCOM_MENU_H */
