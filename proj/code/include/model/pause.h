/**
 * @file pause.h
 * @brief Pause menu state and drawing representation.
 */

#ifndef _LCOM_PAUSE_H_
#define _LCOM_PAUSE_H_

#include <lcom/lcf.h>
#include <string.h>

#include "graphics.h"
#include "utils.h"

/**
 * @brief Enumerates the options available in the pause menu.
 */
typedef enum {
    PAUSE_CONTINUE = 0,
    PAUSE_MENU,
    PAUSE_OPTION_COUNT
} PauseOption;

/**
 * @brief Gets the currently selected option in the pause menu.
 * @return The selected PauseOption.
 */
PauseOption pause_get_selected();

/**
 * @brief Sets the currently selected option in the pause menu.
 * @param opt The new PauseOption to be selected.
 */
void pause_set_selected(PauseOption opt);

/**
 * @brief Draws the pause menu on the screen.
 * @param selected The currently selected pause option.
 */
void draw_pause(PauseOption selected);

#endif /* _LCOM_PAUSE_H_ */
