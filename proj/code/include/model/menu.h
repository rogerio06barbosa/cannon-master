/**
 * @file menu.h
 * @brief Menu state and drawing logic.
 */

#ifndef _LCOM_MENU_H_
#define _LCOM_MENU_H_

#include <lcom/lcf.h>
#include <string.h>

#include "graphics.h"
#include "utils.h"

/**
 * @brief Options for the main menu.
 */
typedef enum {
    MENU_START = 0,
    MENU_CONTROLS,
    MENU_EXIT,
} MenuOption;

/**
 * @brief Identifiers for the various sub-menus.
 */
typedef enum {
    SUBMENU_MAIN,
    SUBMENU_CONTROLS,
    SUBMENU_PLAY,
    SUBMENU_SOLO,
    SUBMENU_WAIT_OPPONENT
} SubMenu;

/**
 * @brief Struct representing the state of the menu.
 */
typedef struct {
    SubMenu current_submenu; /**< @brief The currently active submenu */
    int selected;            /**< @brief Index of the currently highlighted option */
} MenuState;

/**
 * @brief Gets the global menu state.
 * @return Pointer to the MenuState structure.
 */
MenuState* (get_menu_state)();

/**
 * @brief Draws the current menu to the double buffer.
 */
void draw_menu();

/**
 * @brief Draws a specific menu option, handling highlighting.
 * @param text The text of the option.
 * @param y The Y coordinate.
 * @param selected True if the option is currently highlighted.
 */
void draw_menu_option(const char* text, uint16_t y, bool selected, uint16_t selected_color, uint16_t unselected_color);
void draw_menu_option_small(const char* text, uint16_t y, bool selected, uint16_t selected_color, uint16_t unselected_color);

#endif /* _LCOM_MENU_H_ */
