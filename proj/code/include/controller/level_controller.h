/**
 * @file level_controller.h
 * @brief Logic and controller for the game level.
 * * Handles time, score, target spawning/updating, bullets, and collisions.
 */

#ifndef _LCOM_LEVEL_CONTROLLER_H_
#define _LCOM_LEVEL_CONTROLLER_H_

#include <lcom/lcf.h>

#include "graphics.h"
#include "utils.h"
#include "model/target.h"
#include "model/bullet.h"

/** @brief Resets the level timer to its initial value. */
void (reset_level_time)();
/** @brief Decrements the level timer by one second. */
void (decrement_level_time)();

/** @brief Resets the player's level score to 0. */
void (reset_level_score)();
/** * @brief Increments the player's level score.
 * @param points The amount of points to add to the score.
 */
void (increment_level_score)(int points);

/** @brief Spawns a new target in the level if possible. */
void (spawn_target)();
/** @brief Resets and deactivates all targets in the level. */
void (reset_targets)();
/** @brief Updates the positions and animation frames of all active targets. */
void (update_targets)();

/** @brief Resets and deactivates all bullets. */
void (reset_bullets)();
/** @brief Updates the positions and animation frames of all active bullets. */
void (update_bullets)();

/** @brief Fires a bullet from the local player's cannon. */
void (fire_cannon)();
/** * @brief Fires a bullet from the opponent's cannon (multiplayer).
 * @param target_x The X coordinate aimed by the opponent.
 * @param target_y The Y coordinate aimed by the opponent.
 */
void (fire_cannon_opp)(uint16_t target_x, uint16_t target_y);

/**
 * @brief Checks for a bounding-box collision between two rectangles.
 * @return 1 if there is a collision, 0 otherwise.
 */
int (check_collision)(double x1, double y1, int w1, int h1, double x2, double y2, int w2, int h2);

/**
 * @brief Checks if two targets have collided.
 * @return 1 if collided, 0 otherwise.
 */
int (check_target_target_collision)(Target *t1, Target *t2);

/**
 * @brief Checks if a bullet has collided with a target.
 * @return 1 if collided, 0 otherwise.
 */
int (check_bullet_target_collision)(Bullet *b, Target *t);

/** @brief Runs collision checks for all active bullets against all active targets. */
void (check_all_collisions)();

#endif /* _LCOM_LEVEL_CONTROLLER_H_ */
