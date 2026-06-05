#include "model/pause.h"
#include "model/font.h"
#include "assets/assets.h"
#include "controller/pause_controller.h"

static PauseOption selected = PAUSE_CONTINUE;

PauseOption pause_get_selected() {
    return selected;
}

void draw_pause(PauseOption selected_option) {
    memcpy(get_graphics_data()->double_buffer, get_bg_menu_sprite().pixmap, get_graphics_data()->vram_size);
    draw_centered_string("CANNON MASTER", 150, 0xFFFF);
    draw_xpm(selected_option == PAUSE_CONTINUE ? get_continue_btn_on_sprite() : get_continue_btn_sprite(), 500, 300);
    draw_xpm(selected_option == PAUSE_MENU ? get_menu_btn_on_sprite() : get_menu_btn_sprite(), 500, 450);
}
