/**
 * @file state.h
 * @brief Main game state machine and interrupt handlers.
 */

#ifndef _LCOM_STATE_H_
#define _LCOM_STATE_H_

#include <lcom/lcf.h>

#include "utils.h"
#include "keyboard.h"
#include "model/menu.h"
#include "model/leaderboard.h"
#include "model/name_input.h"

/**
 * @brief Enumerates the main states of the game.
 */
enum State {EXIT, MENU, LEVEL, NAME_INPUT, LEADERBOARD, PAUSE};

/**
 * @brief Struct that holds the global game state.
 */
typedef struct {
    int current_state;  /**< @brief The current screen/state of the game */
    int running;        /**< @brief Flag indicating if the game loop should keep running */
    
    int mouse_x;        /**< @brief Current mouse X position */
    int mouse_y;        /**< @brief Current mouse Y position */

    int local_ready;    /**< @brief Flag indicating if the local player is ready (multiplayer) */
    int opp_ready;      /**< @brief Flag indicating if the opponent is ready (multiplayer) */
} GameState;

/**
 * @brief Retrieves the pointer to the global GameState.
 * @return Pointer to the GameState.
 */
GameState* (get_game_state)();

/**
 * @brief Timer interrupt handler callback.
 * @param driver_data Pointer to timer data.
 * @param user_data Pointer to user data (GameState).
 * @return 0 on success.
 */
int timer_cb(DriverData driver_data, UserData user_data);

/**
 * @brief Keyboard interrupt handler callback.
 * @param driver_data Pointer to keyboard data.
 * @param user_data Pointer to user data (GameState).
 * @return 0 on success.
 */
int kbd_cb(DriverData driver_data, UserData user_data);

/**
 * @brief Mouse interrupt handler callback.
 * @param driver_data Pointer to mouse data.
 * @param user_data Pointer to user data (GameState).
 * @return 0 on success.
 */
int mouse_cb(DriverData driver_data, UserData user_data);

/**
 * @brief Processes the data received via the serial port.
 * * Implements a state machine to decode synchronization bytes and action opcodes.
 */
void process_serial_port_data();

#endif /* _LCOM_STATE_H_ */
