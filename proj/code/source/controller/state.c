#include "controller/state.h"
#include "serial_port.h"
#include "timer.h"
#include "keyboard.h"
#include "mouse.h"
#include "model/level.h"
#include "controller/level_controller.h"
#include "assets/assets.h"
#include "model/name_input.h"
#include "model/leaderboard.h"
#include "model/pause.h"
#include "controller/pause_controller.h"
#include "model/menu.h"
#include "controller/menu_controller.h"
#include <math.h>

static GameState gs = { .local_ready = false, .opp_ready = false };

GameState* (get_game_state)() {
    return &gs;
}

int timer_cb(DriverData driver_data, UserData user_data) {
    if (driver_data == NULL || user_data == NULL) {
        return 1;
    }

    TimerData *td = (TimerData *) driver_data;
    GameState *gs = (GameState *) user_data;
    //CounterData *cd = get_counter_data();

    td->ticks++;

    if (gs->current_state == LEVEL) {
        update_targets();
        update_bullets();
        check_all_collisions();

        if (td->ticks % sys_hz() == 0) {
            decrement_level_time();
            if (get_level_time() == 0) {
                gs->current_state = NAME_INPUT;
                name_input_reset();
            }
        }
    }
    
    return 0;
}

// W ou seta cima 
static bool is_nav_up(KeyboardData *kd) {
    if (kd->size == 1 && kd->bytes[0] == W_KEY_MAKE) return true;
    if (kd->size == 2 && kd->bytes[0] == PREFIX_SPECIAL_KEYS
                      && kd->bytes[1] == ARROW_UP_MAKE) return true;
    return false;
}
 
// S ou seta baixo 
static bool is_nav_down(KeyboardData *kd) {
    if (kd->size == 1 && kd->bytes[0] == S_KEY_MAKE) return true;
    if (kd->size == 2 && kd->bytes[0] == PREFIX_SPECIAL_KEYS
                      && kd->bytes[1] == ARROW_DOWN_MAKE) return true;
    return false;
}
 
// A ou seta esquerda
static bool is_nav_left(KeyboardData *kd) {
    if (kd->size == 1 && kd->bytes[0] == A_KEY_MAKE) return true;
    if (kd->size == 2 && kd->bytes[0] == PREFIX_SPECIAL_KEYS
                      && kd->bytes[1] == ARROW_LEFT_MAKE) return true;
    return false;
}
 
//D ou seta direita
static bool is_nav_right(KeyboardData *kd) {
    if (kd->size == 1 && kd->bytes[0] == D_KEY_MAKE) return true;
    if (kd->size == 2 && kd->bytes[0] == PREFIX_SPECIAL_KEYS
                      && kd->bytes[1] == ARROW_RIGHT_MAKE) return true;
    return false;
}
 
//Enter 
static bool is_nav_enter(KeyboardData *kd) {
    return (kd->size == 1 && (kd->bytes[0] == ENTER_KEY_MAKE || kd->bytes[0] == SPACE_KEY_MAKE));
}

int kbd_cb(DriverData driver_data, UserData user_data) {
    KeyboardData *kd = (KeyboardData *) driver_data;
    GameState *gs = (GameState *) user_data;

    if (!kd->make)
        return 0;
    
    if (gs->current_state == NAME_INPUT) {
        /* raw scancode — passa bytes[0] directamente */
        if (name_input_handle_key(kd->bytes[0])) {
            /* Nome confirmado: insere, guarda e mostra leaderboard */
            leaderboard_insert(name_input_get(), get_level_state()->score);
            leaderboard_save();
            gs->current_state = LEADERBOARD;
        }
        return 0;
    }
 
    if (gs->current_state == LEADERBOARD) {
        if (kd->bytes[0] == ENTER_KEY_MAKE || kd->bytes[0] == SPACE_KEY_MAKE) {
            gs->current_state = MENU;
            get_menu_state()->current_submenu = SUBMENU_MAIN;
            get_menu_state()->selected = 0;
        }
        return 0;
    }
    if (gs->current_state == MENU) {
        MenuState *ms = get_menu_state();

        if (ms->current_submenu == SUBMENU_WAIT_OPPONENT) {
            if (kd->size == 1 && kd->bytes[0] == SPACE_KEY_MAKE) {
                send_char(SP_SYNC_BYTE);
                send_char(SP_OP_DISCONNECT);

                gs->local_ready = false;
                gs->opp_ready = false;
                get_level_state()->is_multiplayer = false;

                ms->current_submenu = SUBMENU_PLAY;
                ms->selected = 1; 
                return 0;
            }
        }

        if (is_nav_up(kd)) {
            menu_move_up();
        } else if (is_nav_down(kd)) {
            menu_move_down();
        } else if (is_nav_enter(kd)) {
            menu_select_option(gs);
        }
    } else if (gs->current_state == LEVEL) {
        if (is_nav_left(kd)) {
            /* TODO */
        } else if (is_nav_right(kd)) {
            /* TODO */
        } else if (is_nav_up(kd)) {
            /* TODO */
        } else if (is_nav_down(kd)) {
            /* TODO */
        } else if (is_nav_enter(kd)) {
            gs->current_state = PAUSE;
        }    
    } else if (gs->current_state == PAUSE) {

        if (is_nav_up(kd)) {
            pause_move_up();
        }

        else if (is_nav_down(kd)) {
            pause_move_down();
        }

        else if (is_nav_enter(kd)) {

            switch (pause_get_selected()) {

                case PAUSE_CONTINUE:
                    gs->current_state = LEVEL;
                    break;

                case PAUSE_MENU:
                    gs->current_state = MENU;
                    break;

                default:
                    break;
            }
        }
    }
    
    return 0;
}

int mouse_cb(DriverData driver_data, UserData user_data) {
    MouseData *md = (MouseData *) driver_data;
    GameState *gs = (GameState *) user_data;

    GraphicsData *gd = get_graphics_data();
    LevelState *ls = get_level_state();

    int sense = 3;
    
    gs->mouse_x += (md->p.delta_x * sense);
    gs->mouse_y -= (md->p.delta_y * sense);

    int crosshair_width = get_crosshair_sprite().img.width;
    int crosshair_height = get_crosshair_sprite().img.height;    
    if (gs->mouse_x < 0) gs->mouse_x = 0;
    if (gs->mouse_y < 0) gs->mouse_y = 0;
    if (gs->mouse_x > gd->vmi.XResolution - crosshair_width) gs->mouse_x = gd->vmi.XResolution - crosshair_width;
    if (gs->mouse_y > gd->vmi.YResolution - crosshair_height) gs->mouse_y = gd->vmi.YResolution - crosshair_height;    

    md->p.delta_x = 0;
    md->p.delta_y = 0;

    if (!ls->is_multiplayer) {
        int cannon_center_x = 520 + (get_cannon1_sprite().img.width / 2);
        int cannon_center_y = 730 + (get_cannon1_sprite().img.height / 2);

        int delta_x = gs->mouse_x - cannon_center_x;
        int delta_y = gs->mouse_y - cannon_center_y; 

        double angle = atan2(delta_y, delta_x);
        get_level_state()->cannon_angle = angle;

        if (gs->current_state == LEVEL && md->p.lb) { 
            fire_cannon(); 
        }
    }
    else {
        int base_x = (get_level_state()->player_id == 1) ? 320 : 720;
        int cannon_center_x = base_x + (get_cannon1_sprite().img.width / 2);
        int cannon_center_y = 730 + (get_cannon1_sprite().img.height / 2);
        int delta_x = gs->mouse_x - cannon_center_x;
        int delta_y = gs->mouse_y - cannon_center_y; 
        get_level_state()->cannon_angle = atan2(delta_y, delta_x);

        if (md->p.delta_x != 0 || md->p.delta_y != 0) {
            send_char(SP_SYNC_BYTE);
            send_char(SP_OP_MOUSE_MOVE);
            send_char((uint8_t)(gs->mouse_x & 0xFF));
            send_char((uint8_t)((gs->mouse_x >> 8) & 0xFF)); 
            send_char((uint8_t)(gs->mouse_y & 0xFF)); 
            send_char((uint8_t)((gs->mouse_y >> 8) & 0xFF));
        }

        if (gs->current_state == LEVEL && md->p.lb) { 
            fire_cannon();
            
            if (get_level_state()->is_multiplayer) {
                send_char(SP_SYNC_BYTE);
                send_char(SP_OP_FIRE);
                send_char((uint8_t)(gs->mouse_x & 0xFF));
                send_char((uint8_t)((gs->mouse_x >> 8) & 0xFF)); 
                send_char((uint8_t)(gs->mouse_y & 0xFF)); 
                send_char((uint8_t)((gs->mouse_y >> 8) & 0xFF));
            }
        }
    }

    return 0;
}

void process_serial_port_data() {
    static int state = 0;
    static uint16_t opp_x = 0, opp_y = 0;
    static uint8_t current_op = 0; 
    uint8_t byte;

    while (sp_pop_byte(&byte) == 0) {
        switch (state) {
            case 0:
                if (byte == SP_SYNC_BYTE) state = 1;
                break;
            case 1:
                if (byte == SP_OP_FIRE || byte == SP_OP_MOUSE_MOVE) {
                    current_op = byte;
                    state = 2;
                } 
                else if (byte == SP_OP_READY) {
                    gs.opp_ready = true;
                    state = 0; 

                    if (gs.local_ready) {
                        get_level_state()->player_id = 1;

                        srand(12345); 
                        reset_level_time();
                        reset_level_score();
                        reset_targets();
                        reset_bullets();
                        get_level_state()->is_multiplayer = 1;
                        gs.current_state = LEVEL;

                        gs.local_ready = false;
                        gs.opp_ready = false;
                    }
                } 
                else if (byte == SP_OP_DISCONNECT) {
                    gs.local_ready = false;
                    gs.opp_ready = false;
                    get_level_state()->is_multiplayer = false;
                    
                    gs.current_state = MENU;
                    get_menu_state()->current_submenu = SUBMENU_MAIN;
                    get_menu_state()->selected = 0;
                    
                    state = 0;
                }
                else if (byte == SP_SYNC_BYTE) {
                    state = 1;
                }
                else {
                    state = 0;
                }
                break;
            case 2:
                opp_x = byte;
                state = 3;
                break;
            case 3:
                opp_x |= (byte << 8);
                state = 4;
                break;
            case 4:
                opp_y = byte;
                state = 5;
                break;
            case 5:
                opp_y |= (byte << 8);
                
                if (current_op == SP_OP_FIRE) {
                    fire_cannon_opp(opp_x, opp_y);
                } 
                else if (current_op == SP_OP_MOUSE_MOVE) {
                    int opp_base = (get_level_state()->player_id == 1) ? 720 : 320;
                    double cx = opp_base + (get_cannon2_sprite().img.width / 2.0);
                    double cy = 730.0 + (get_cannon2_sprite().img.height / 2.0);
                    double dx = opp_x - cx;
                    double dy = opp_y - cy;
                    get_level_state()->cannon_angle_opp = atan2(dy, dx);
                }
                state = 0;
                break;
        }
    }
}
