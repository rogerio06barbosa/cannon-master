/**
 * @file target.h
 * @brief Definition and management of game targets (enemies/objects).
 */

#ifndef _LCOM_TARGET_H_
#define _LCOM_TARGET_H_

#include <lcom/lcf.h>

#include "graphics.h"

#define MAX_TARGETS 10 /**< @brief Maximum number of targets allowed simultaneously on screen */

/**
 * @brief Enumerates the different types of targets available in the game.
 */
typedef enum {
    TARGET_NORMAL, /**< @brief A normal asteroid target (1 HP, normal speed) */
    TARGET_WALKER, /**< @brief A fast laser/walker target (1 HP, fast horizontal movement) */
    TARGET_HEAVY   /**< @brief A heavy moon target (3 HP, slow movement, yields more points) */
} TargetType;

/**
 * @brief Struct representing a game target entity.
 */
typedef struct {
    double x;               /**< @brief Current X coordinate of the target */
    double y;               /**< @brief Current Y coordinate of the target */
    int width;              /**< @brief Width of the target's bounding box */
    int height;             /**< @brief Height of the target's bounding box */
    double spawn_time;      /**< @brief Frequency at which this type of target spawns */
    double dispawn_time;    /**< @brief Maximum lifespan of the target in seconds */
    double time_left;       /**< @brief Time remaining until the target naturally despawns */
    double vx;              /**< @brief Velocity in the X axis direction */
    double vy;              /**< @brief Velocity in the Y axis direction */
    double speed;           /**< @brief Speed multiplier for the target's movement */
    int active;             /**< @brief 1 if the target is currently in play, 0 otherwise */
    int hit;                /**< @brief 1 if the target took lethal damage and is exploding */
    int anim_ticks;         /**< @brief Internal tick counter for updating animation frames */
    animated_sprite_t anim; /**< @brief The animated sprite associated with the target */
    TargetType type;        /**< @brief The specific class/type of the target */
    int hp;                 /**< @brief Current Health Points of the target */
    int flash_ticks;        /**< @brief Number of ticks the target flashes white when taking damage */
    int score_value;        /**< @brief Points awarded to the player upon destroying the target */
} Target;

/**
 * @brief Gets the global array of targets.
 * @return Pointer to the target array.
 */
Target* (get_targets)();

/**
 * @brief Sets the global spawn interval for targets.
 * @param seconds The new spawn interval in seconds.
 */
void (set_target_spawn_time)(double seconds);

/**
 * @brief Sets the global despawn time (lifespan) for targets.
 * @param seconds The new despawn time in seconds.
 */
void (set_target_dispawn_time)(double seconds);

/**
 * @brief Sets the global baseline speed for targets.
 * @param speed The new speed multiplier.
 */
void (set_target_speed)(double speed);

/**
 * @brief Gets the current spawn interval for targets.
 * @return The spawn interval in seconds.
 */
double (get_target_spawn_time)();

/**
 * @brief Gets the current despawn time (lifespan) for targets.
 * @return The despawn time in seconds.
 */
double (get_target_dispawn_time)();

/**
 * @brief Gets the current baseline speed for targets.
 * @return The baseline speed multiplier.
 */
double (get_target_speed)();

/**
 * @brief Draws all currently active targets on the screen.
 * * Handles drawing healthy states, damage flashes, and explosion animations.
 */
void (draw_targets)();

#endif /* _LCOM_TARGET_H_ */
