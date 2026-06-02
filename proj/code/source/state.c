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
    // TO DO
    /*
    MouseData *md = (MouseData *) driver_data;
    GameState *gs = (GameState *) user_data;

    // Se o pacote do rato estiver completo e formou a struct
    // if (gs->current_state == MENU && md->left_click) {
    //      button_click();
    // }
    */
    return 0;
}
