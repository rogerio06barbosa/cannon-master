#ifndef _LCOM_STATE_H_
#define _LCOM_STATE_H_

#include <lcom/lcf.h>

#include "utils.h"
#include "keyboard.h"
#include "model/menu.h"
#include "model/leaderboard.h"
#include "model/name_input.h"

enum State {EXIT, MENU, LEVEL, NAME_INPUT, LEADERBOARD, PAUSE};

typedef struct {
    int current_state; 
    int running;
    
    int mouse_x;
    int mouse_y;

    int local_ready;
    int opp_ready;
} GameState;

GameState* (get_game_state)();

int timer_cb(DriverData driver_data, UserData user_data);
int kbd_cb(DriverData driver_data, UserData user_data);
int mouse_cb(DriverData driver_data, UserData user_data);

void process_serial_port_data();

#endif /* _LCOM_STATE_H */
