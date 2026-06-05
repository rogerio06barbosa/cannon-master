/**
 * @file bullet.h
 * @brief Definition and management of bullets.
 */

#ifndef _LCOM_BULLET_H_
#define _LCOM_BULLET_H_

#include <lcom/lcf.h>
#include "graphics.h"

#define MAX_BULLETS 5 /**< @brief Maximum number of bullets allowed simultaneously */

/**
 * @brief Struct representing a bullet entity.
 */
typedef struct {
    double max_distance;      /**< @brief Maximum travel distance before despawning */
    double traveled_distance; /**< @brief Distance traveled so far */
    double x, y;              /**< @brief Current X and Y coordinates */
    double vx, vy;            /**< @brief Velocity in X and Y directions */
    int active;               /**< @brief Flag indicating if bullet is currently in use */
    int anim_ticks;           /**< @brief Counter for animation timing */
    int is_local;             /**< @brief 1 if shot by local player, 0 if shot by opponent */
    animated_sprite_t anim;   /**< @brief Animated sprite associated with the bullet */
} Bullet;

/**
 * @brief Gets the array of bullets.
 * @return Pointer to the bullet array.
 */
Bullet* (get_bullets)();

/**
 * @brief Draws all active bullets on the screen.
 */
void (draw_bullets)();

#endif /* _LCOM_BULLET_H_ */
