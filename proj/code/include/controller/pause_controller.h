/**
 * @file pause_controller.h
 * @brief Logic and controller for the pause menu.
 */

#ifndef _LCOM_PAUSE_CONTROLLER_H_
#define _LCOM_PAUSE_CONTROLLER_H_

#include <lcom/lcf.h>
#include <string.h>

#include "graphics.h"
#include "utils.h"

/** @brief Moves the pause menu selection upwards. */
void pause_move_up();

/** @brief Moves the pause menu selection downwards. */
void pause_move_down();

#endif /* _LCOM_PAUSE_CONTROLLER_H_ */
