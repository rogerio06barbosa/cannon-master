/**
 * @file level.h
 * @brief Level state and drawing representation.
 */

#ifndef _LCOM_LEVEL_H_
#define _LCOM_LEVEL_H_

#include <lcom/lcf.h>
#include "graphics.h"

/**
 * @brief Enumerates the level options.
 */
typedef enum {
    LEVEL_HOME = 0
} LevelOption;

/**
 * @brief Struct representing the current level state.
 */
typedef struct {
    LevelOption selected;       /**< @brief Currently selected option in level UI */
    int time_left;              /**< @brief Time remaining in the level (in seconds) */
    int score;                  /**< @brief Local player's score */
    int score_opp;              /**< @brief Opponent's score (if multiplayer) */
    double cannon_angle;        /**< @brief Angle of the local player's cannon */
    double cannon_angle_opp;    /**< @brief Angle of the opponent's cannon */
    int is_multiplayer;         /**< @brief Flag for multiplayer mode */
    int player_id;              /**< @brief Identifies if local is player 1 or 2 */
    int level;                  /**< @brief Current difficulty level (1, 2, or 3) */
} LevelState;

/**
 * @brief Gets the current level state.
 * @return Pointer to the LevelState structure.
 */
LevelState* (get_level_state)();

/**
 * @brief Gets the currently selected level option.
 * @return The selected LevelOption.
 */
LevelOption (level_get_selected)();

/**
 * @brief Gets the time remaining in the level.
 * @return Time left in seconds.
 */
int (get_level_time)();

/**
 * @brief Draws the entire level scene (background, targets, cannons, UI).
 * @param selected The currently selected level UI option.
 * @param mouse_x The current mouse X coordinate.
 * @param mouse_y The current mouse Y coordinate.
 */
void (draw_level)(LevelOption selected, int mouse_x, int mouse_y);

#endif /* _LCOM_LEVEL_H_ */
