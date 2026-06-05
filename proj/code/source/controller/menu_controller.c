#include "model/menu.h"
#include "controller/menu_controller.h"
#include "controller/state.h"
#include "model/level.h"
#include "controller/level_controller.h"
#include "serial_port.h"

void (menu_move_up)() {
    MenuState *ms = get_menu_state();

    if (ms->current_submenu == SUBMENU_WAIT_OPPONENT || ms->current_submenu == SUBMENU_CONTROLS) return;

    int max_opt = 3;
    if (ms->current_submenu == SUBMENU_SOLO) {
        max_opt = 4;
    } else if (ms->current_submenu == SUBMENU_MAIN) {
        max_opt = 4;
    }
    if (ms->selected == 0) {
        ms->selected = max_opt - 1;
    } else {
        ms->selected--;
    }
}

void (menu_move_down)() {
    MenuState *ms = get_menu_state();

    if (ms->current_submenu == SUBMENU_WAIT_OPPONENT || ms->current_submenu == SUBMENU_CONTROLS) return;

    int max_opt = 3;
    if (ms->current_submenu == SUBMENU_SOLO) {
        max_opt = 4;
    } else if (ms->current_submenu == SUBMENU_MAIN) {
        max_opt = 4;
    }
    ms->selected = (ms->selected + 1) % max_opt;
}

void (menu_select_option)(void *gs_void) {
    GameState *gs = (GameState *) gs_void;
    MenuState *ms = get_menu_state();

    switch (ms->current_submenu) {
        case SUBMENU_MAIN:
            if (ms->selected == 0) { // Start
                ms->current_submenu = SUBMENU_PLAY;
                ms->selected = 0;
            } else if (ms->selected == 1) { // Controls
                ms->current_submenu = SUBMENU_CONTROLS;
                ms->selected = 0;
            } else if (ms->selected == 2) { // Exit
                gs->current_state = EXIT;
            } else if (ms->selected == 3) { // Leaderboard
                gs->current_state = LEADERBOARD;
            }
            break;
        case SUBMENU_CONTROLS:
            // Back
            ms->current_submenu = SUBMENU_MAIN;    
            break;
        case SUBMENU_PLAY:
            if (ms->selected == 0) { // Solo
                get_level_state()->is_multiplayer = false;
                ms->current_submenu = SUBMENU_SOLO;
                ms->selected = 0;
            } else if (ms->selected == 1) { // 1vs1
                gs->local_ready = true;

                if (gs->opp_ready) {
                    get_level_state()->player_id = 2;

                    send_char(SP_SYNC_BYTE);
                    send_char(SP_OP_READY);

                    srand(12345);
                    reset_level_time();
                    reset_level_score();
                    reset_targets();
                    reset_bullets();
                    get_level_state()->is_multiplayer = 1;
                    gs->current_state = LEVEL;

                    gs->local_ready = false;
                    gs->opp_ready = false;
                } else {
                    get_level_state()->player_id = 1;

                    ms->current_submenu = SUBMENU_WAIT_OPPONENT;
                    send_char(SP_SYNC_BYTE);
                    send_char(SP_OP_READY);
                }
            } else if (ms->selected == 2) { // Back
                ms->current_submenu = SUBMENU_MAIN;
                ms->selected = 0;
            }
            break;
        case SUBMENU_SOLO:
            if (ms->selected == 0) { // Level 1
                get_level_state()->level = 1;
                set_target_spawn_time(1.5);
                set_target_dispawn_time(5.0);
                set_target_speed(2.0);
                gs->current_state = LEVEL;
                reset_level_time();
                reset_level_score();
                reset_targets();
                reset_bullets();
            } else if (ms->selected == 1) { // Level 2
                get_level_state()->level = 2;
                set_target_spawn_time(1.0);
                set_target_dispawn_time(4.0);
                set_target_speed(3.5);
                gs->current_state = LEVEL;
                reset_level_time();
                reset_targets();
                reset_bullets();
                reset_level_score();
            } else if (ms->selected == 2) { // Level 3
                get_level_state()->level = 3;
                set_target_spawn_time(0.6);
                set_target_dispawn_time(3.0);
                set_target_speed(5.5);
                gs->current_state = LEVEL;
                reset_level_time();
                reset_targets();
                reset_bullets();
                reset_level_score();
            } else if (ms->selected == 3) { // Back
                ms->current_submenu = SUBMENU_PLAY;
                ms->selected = 0;
            }
            break;
        case SUBMENU_WAIT_OPPONENT:
            gs->local_ready = false;
            send_char(SP_SYNC_BYTE);
            send_char(SP_OP_DISCONNECT); 
            ms->current_submenu = SUBMENU_PLAY;    
            ms->selected = 1;   
            break;
    }
}
