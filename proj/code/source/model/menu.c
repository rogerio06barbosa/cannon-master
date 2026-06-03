#include "model/menu.h"
#include "assets/assets.h"
#include "state.h"

void draw_menu() {
    draw_xpm(get_bg_sprite(), 0, 0);

    draw_xpm(get_start_btn_on_sprite(), 500, 350);
    draw_xpm(get_controls_btn_sprite(), 500, 500);
    draw_xpm(get_exit_btn_sprite(), 500, 650);

    GameState *gs = get_game_state();
    draw_xpm(get_crosshair_sprite(), gs->mouse_x, gs->mouse_y);
    
}
