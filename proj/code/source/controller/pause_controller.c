#include "model/pause.h"
#include "controller/pause_controller.h"
#include "controller/state.h"
#include "model/menu.h"

void pause_move_up() {
    PauseOption sel = pause_get_selected();
    if (sel == 0) pause_set_selected(1);
    else pause_set_selected(sel - 1);
}

void pause_move_down() {
    PauseOption sel = pause_get_selected();
    pause_set_selected((sel + 1) % 2);
}

void pause_select_option(GameState *gs) {
    PauseOption sel = pause_get_selected();
    if (sel == PAUSE_CONTINUE) {
        gs->current_state = LEVEL; 
    } else {
        gs->current_state = MENU; 
        get_menu_state()->current_submenu = SUBMENU_MAIN;
    }
}
