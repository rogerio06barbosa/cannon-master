#ifndef _LCOM_BULLET_H_
#define _LCOM_BULLET_H_

#include <lcom/lcf.h>

#include "graphics.h"

#define MAX_BULLETS 5

typedef struct {
    double max_distance;
    double traveled_distance;
    double x, y;            
    double vx, vy;          
    int active;            
    int anim_ticks;   
    int is_local;      
    animated_sprite_t anim; 
} Bullet;

Bullet* (get_bullets)();

void (draw_bullets)();

#endif /* _LCOM_BULLET_H */
