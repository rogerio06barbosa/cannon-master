#include "model/level.h"
#include "model/target.h"
#include "assets/assets.h"
#include "model/font.h"
#include <stdlib.h>
#include <math.h>

static Target targets[MAX_TARGETS];
static double target_spawn_time = 1.5;
static double target_dispawn_time = 8.0;
static double target_speed = 2.0;

Target* (get_targets)() {
    return targets;
}

void (set_target_spawn_time)(double seconds) {
    target_spawn_time = seconds;
}

void (set_target_dispawn_time)(double seconds) {
    target_dispawn_time = seconds;
}

void (set_target_speed)(double speed) {
    target_speed = speed;
}

double (get_target_spawn_time)() {
    return target_spawn_time;
}

double (get_target_dispawn_time)() {
    return target_dispawn_time;
}

double (get_target_speed)() {
    return target_speed;
}

void (draw_targets)() {
    Target *targets = get_targets();

    for (int i = 0; i < MAX_TARGETS; i++) {
        if (targets[i].active) {
            if (targets[i].hit) {
                if (targets[i].type == TARGET_WALKER) {

                }
                else if (targets[i].type == TARGET_HEAVY) {
                    sprite_t current_frame = targets[i].anim.pixmaps[targets[i].anim.cur_pixamp];
                    if (current_frame.pixmap == NULL) {
                        continue; 
                    }
                    draw_xpm(current_frame, (int)targets[i].x, (int)targets[i].y);
                }
                else {
                    sprite_t current_frame = targets[i].anim.pixmaps[targets[i].anim.cur_pixamp];
                    if (current_frame.pixmap == NULL) {
                       continue; 
                    }
                    draw_xpm(current_frame, (int)targets[i].x, (int)targets[i].y);
                }
            } else {
                if (targets[i].type == TARGET_WALKER) {
                    sprite_t current_frame = targets[i].anim.pixmaps[targets[i].anim.cur_pixamp];
                    if (current_frame.pixmap == NULL) {
                        continue; 
                    }
                    draw_xpm(current_frame, (int)targets[i].x, (int)targets[i].y);
                } else if (targets[i].type == TARGET_HEAVY) {
                    if (targets[i].flash_ticks > 0 && (targets[i].flash_ticks % 2 == 0)) {
                        vg_draw_rectangle((uint16_t)targets[i].x, (uint16_t)targets[i].y, (uint16_t)targets[i].width, (uint16_t)targets[i].height, 0xFFFF);
                    } else {
                        sprite_t current_frame = targets[i].anim.pixmaps[targets[i].anim.cur_pixamp];
                        draw_xpm(current_frame, (int)targets[i].x, (int)targets[i].y);
                    }
                } else {
                    sprite_t current_frame = targets[i].anim.pixmaps[targets[i].anim.cur_pixamp];
                    draw_xpm(current_frame, (int)targets[i].x, (int)targets[i].y);
                }
            }
        }    
    }
}
