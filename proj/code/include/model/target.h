#ifndef _LCOM_TARGET_H_
#define _LCOM_TARGET_H_

#include <lcom/lcf.h>

#include "graphics.h"

#define MAX_TARGETS 10

typedef enum {
    TARGET_NORMAL,
    TARGET_WALKER,
    TARGET_HEAVY
} TargetType;

typedef struct {
    double x;
    double y;
    int width;
    int height;
    double spawn_time;    
    double dispawn_time;  
    double time_left;
    double vx;
    double vy;
    double speed;     
    int active;
    int hit;
    int anim_ticks;
    animated_sprite_t anim; 
    TargetType type;
    int hp;
    int flash_ticks;
    int score_value;
} Target;

Target* (get_targets)();
void (set_target_spawn_time)(double seconds);
void (set_target_dispawn_time)(double seconds);
void (set_target_speed)(double speed);
double (get_target_spawn_time)();
double (get_target_dispawn_time)();
double (get_target_speed)();

void (draw_targets)();

#endif /* _LCOM_TARGET_H */
