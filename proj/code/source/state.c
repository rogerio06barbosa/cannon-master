#include "state.h"
#include "timer.h"
#include "keyboard.h"
#include "mouse.h"

static GameState gs;

GameState* (get_game_state)() {
    return &gs;
}

int timer_cb(DriverData driver_data, UserData user_data) {
    // TODO
    /*
    TimerData *timer = (TimerData *) driver_data;
    GameState *gs = (GameState *) user_data;
    CounterData *cd = get_counter_data();

    // Exemplo: Atualizar a física do jogo a cada "tick"
    if (gs->current_state == LEVEL) {
        // move_targets();
    }
    */
    return 0;
}

int kbd_cb(DriverData driver_data, UserData user_data) {
    KeyboardData *kd = (KeyboardData *) driver_data;
    GameState *gs = (GameState *) user_data;

    if (kd->scancode == ESC_KEY_BREAK) {    
        if (gs->current_state == MENU) {
            gs->current_state = EXIT;
        }
        else if (gs->current_state == LEVEL) {
            gs->current_state = MENU; 
        }
    }
    
    return 0;
}

int mouse_cb(DriverData driver_data, UserData user_data) {

    MouseData *md = (MouseData *) driver_data;
    GameState *gs = (GameState *) user_data;

    gs->mouse_x += md->p.delta_x;
    gs->mouse_y -= md->p.delta_y;

    if (gs->mouse_x < 0) gs->mouse_x = 0;
    if (gs->mouse_y < 0) gs->mouse_y = 0;

    if (gs->mouse_x > 1270) gs->mouse_x = 1270;
    if (gs->mouse_y > 1014) gs->mouse_y = 1014;

    return 0;
}
