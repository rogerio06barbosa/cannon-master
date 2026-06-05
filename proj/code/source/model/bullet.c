#include "model/level.h"
#include "assets/assets.h"
#include "model/font.h"
#include "model/bullet.h"
#include <stdlib.h>
#include <math.h>

static Bullet list_bullets[MAX_BULLETS];

Bullet* (get_bullets)() {
    return list_bullets;
}

void (draw_bullets)() {
    Bullet *bullets = get_bullets();

    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active) {
            sprite_t current_frame = bullets[i].anim.pixmaps[bullets[i].anim.cur_pixamp];
            double bullet_angle = atan2(bullets[i].vy, bullets[i].vx);
            draw_xpm_rotated(current_frame, (int)bullets[i].x, (int)bullets[i].y, bullet_angle);
        }
    }
}
