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
    // TO DO
    /*
    KeyboardData *kd = (KeyboardData *) driver_data;
    GameState *gs = (GameState *) user_data;

    // Só atua se o scancode estiver completo (kd->size == 0 após processar)
    if (kd->size == 0) {
        if (kbd_is_esc()) {
            gs->current_state = EXIT; // Sai do jogo se carregar no ESC
        }
        
        // Exemplo: Mover jogador no nível
        if (gs->current_state == LEVEL) {
            // se kd->bytes for a tecla 'W', move para cima, etc.
        }
    }
    */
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
