#include "model/pause.h"
#include "model/font.h"
#include "assets/assets.h"
#include "graphics.h"

static PauseOption selected = PAUSE_CONTINUE;

PauseOption pause_get_selected() {
    return selected;
}

void pause_move_up() {
    if (selected == 0)
        selected = PAUSE_OPTION_COUNT - 1;
    else
        selected--;
}

void pause_move_down() {
    selected = (selected + 1) % PAUSE_OPTION_COUNT;
}

void draw_pause(PauseOption selected_option) {

    memcpy(get_graphics_data()->double_buffer,
           get_bg_menu_sprite().pixmap,
           get_graphics_data()->vram_size);

    draw_string(get_font_sprite(), "PAUSED", 400, 150);

    draw_xpm(
    selected_option == PAUSE_CONTINUE ?
    get_continue_btn_on_sprite() :
    get_continue_btn_sprite(),
    430, 320
    );

    draw_xpm(
    selected_option == PAUSE_MENU ?
    get_menu_btn_on_sprite() :
    get_menu_btn_sprite(),
    430, 470
    );
}

