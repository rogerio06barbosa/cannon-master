#include "model/menu.h"
#include "assets/assets.h"

static MenuState ms = { .selected = MENU_PLAY };

MenuState* (get_menu_state)() {
    return &ms;
}

void (menu_move_up)() {
    if (ms.selected == 0)
        ms.selected = MENU_OPTION_COUNT - 1;
    else
        ms.selected--;
}

void (menu_move_down)() {
    ms.selected = (ms.selected + 1) % MENU_OPTION_COUNT;
}

MenuOption (menu_get_selected)() {
    return ms.selected;
}

void draw_menu() {
    draw_xpm(get_bg_sprite(), 0, 0);
    
}
