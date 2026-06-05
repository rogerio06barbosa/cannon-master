#ifndef _LCOM_LEVEL_CONTROLLER_H_
#define _LCOM_LEVEL_CONTROLLER_H_

#include <lcom/lcf.h>

#include "graphics.h"
#include "utils.h"
#include "model/target.h"
#include "model/bullet.h"

void (reset_level_time)();
void (decrement_level_time)();

void (reset_level_score)();
void (increment_level_score)(int points);

void (spawn_target)();
void (reset_targets)();
void (update_targets)();

void (reset_bullets)();
void (update_bullets)();

void (fire_cannon)();
void (fire_cannon_opp)(uint16_t target_x, uint16_t target_y);

int (check_collision)(double x1, double y1, int w1, int h1, double x2, double y2, int w2, int h2);
int (check_target_target_collision)(Target *t1, Target *t2);
int (check_bullet_target_collision)(Bullet *b, Target *t);
void (check_all_collisions)();

// void (level_move_up)();
// void (level_move_down)();

#endif /* _LCOM_LEVEL_CONTROLLER_H */
