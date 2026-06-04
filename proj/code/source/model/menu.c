#include "model/menu.h"
#include "assets/assets.h"
#include "controller/state.h"
#include "model/font.h"

static MenuState ms = { .selected = MENU_START };
   
MenuState* (get_menu_state)() {
    return &ms;
}

MenuOption (menu_get_selected)() {
    return ms.selected;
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

void draw_menu(MenuOption selected) {
    memcpy(get_graphics_data()->double_buffer, get_bg_menu_sprite().pixmap, get_graphics_data()->vram_size);

    char text[50]; 
    sprintf(text, "CANNON MASTER"); 
    draw_string(get_font_sprite(), text, 250, 150);

    draw_xpm(selected == MENU_START     ? get_start_btn_on_sprite()    : get_start_btn_sprite(),    500, 350);
    draw_xpm(selected == MENU_CONTROLS ? get_controls_btn_on_sprite() : get_controls_btn_sprite(), 500, 500);
    draw_xpm(selected == MENU_EXIT     ? get_exit_btn_on_sprite()     : get_exit_btn_sprite(),     500, 650);
}
