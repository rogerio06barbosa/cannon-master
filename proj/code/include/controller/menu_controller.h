/**
 * @file menu_controller.h
 * @brief Logic and controller for the main menu.
 * * Handles keyboard navigation and option selection in the menus.
 */

#ifndef _LCOM_MENU_CONTROLLER_H_
#define _LCOM_MENU_CONTROLLER_H_

#include <lcom/lcf.h>
#include <string.h>

#include "model/menu.h"

/** @brief Moves the menu selection upwards. */
void (menu_move_up)();

/** @brief Moves the menu selection downwards. */
void (menu_move_down)();

/** * @brief Executes the action corresponding to the currently selected menu option.
 * @param gs Pointer to the main GameState, allowing state transitions.
 */
void (menu_select_option)(void *gs);

#endif /* _LCOM_MENU_CONTROLLER_H_ */
