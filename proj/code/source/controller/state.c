#include "controller/state.h"

#include "timer.h"
#include "keyboard.h"
#include "mouse.h"
#include "model/level.h"
#include "controller/level_controller.h"
#include "assets/assets.h"
#include "model/pause.h"

#include <math.h>

static GameState gs;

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
        if (td->ticks % sys_hz() == 0) {
            decrement_level_time();
            if (get_level_time() == 0) {
                gs->current_state = MENU;
            }
        }
        /*
        // Exemplo: Atualizar a física do jogo a cada "tick"
        // move_targets();
        */
    }

    /*
    GameState *gs = (GameState *) user_data;
    CounterData *cd = get_counter_data(); 

    switch (gs->current_state) {
        case MENU:
            // Lógica do menu (ex: animação dos botões a piscar, etc.)
            break;
            
        case LEVEL:        
            // 1. Reduzir o tempo de jogo (ex: a cada 60 frames, passou 1 segundo)
            if (cd->counter % 60 == 0) {
                // level_decrease_time();
            }

            // 2. Mover as coisas do nível
            // update_ball_physics();
            // move_enemies();
            
            // 3. Verificar colisões
            // check_collisions();

            break;
            
        case EXIT:
            break;
    }
    */
    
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

    /*
    if (kd->scancode == ESC_KEY_BREAK) {    
        if (gs->current_state == MENU) {
            gs->current_state = EXIT;
        }
        else if (gs->current_state == LEVEL) {
            gs->current_state = MENU; 
        }
        return 0;
    }
    */
 
    // processa apenas make codes
    if (!kd->make)
        return 0;
 
    // menu nav + confirmação
    if (gs->current_state == MENU) {
        if (is_nav_up(kd)) {
            menu_move_down();
        } else if (is_nav_down(kd)) {
            menu_move_up();
        } else if (is_nav_enter(kd)) {
            switch (menu_get_selected()) {
                case MENU_START:
                    gs->current_state = LEVEL;
                    reset_level_time();
                    reset_targets();
                    break;
                case MENU_CONTROLS:
                    // gs->current_state = CONTROLS; // quando tiveres esse estado
                    break;
                case MENU_EXIT:
                    gs->current_state = EXIT;
                    break;
                default:
                    break;
            }
        }
    }else if (gs->current_state == LEVEL) {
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
    }else if (gs->current_state == PAUSE) {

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

    int cannon_center_x = 520 + (get_cannon1_sprite().img.width / 2);
    int cannon_center_y = 730 + (get_cannon1_sprite().img.height / 2);

    int delta_x = gs->mouse_x - cannon_center_x;
    int delta_y = gs->mouse_y - cannon_center_y; 

    double angle = atan2(delta_y, delta_x);
    get_level_state()->cannon_angle = angle;

    if (gs->current_state == LEVEL && md->p.lb) { 
        fire_cannon(); 
    }

    return 0;
}
