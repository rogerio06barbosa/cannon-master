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
                sprite_t current_frame = targets[i].anim.pixmaps[targets[i].anim.cur_pixamp];
                draw_xpm(current_frame, (int)targets[i].x, (int)targets[i].y);
            } else {
                if (targets[i].type == TARGET_WALKER) {
                    uint16_t screen_width = get_graphics_data()->vmi.XResolution;
                    if (screen_width == 0) screen_width = 1280;

                    int draw_x = (int)targets[i].x;
                    int draw_y = (int)targets[i].y;
                    int draw_w = targets[i].width;
                    int draw_h = targets[i].height;

                    if (draw_x < 0) {
                        draw_w += draw_x;
                        draw_x = 0;
                    }
                    if (draw_x + draw_w > screen_width) {
                        draw_w = screen_width - draw_x;
                    }
                    if (draw_w > 0 && draw_h > 0) {
                        vg_draw_rectangle((uint16_t)draw_x, (uint16_t)draw_y, (uint16_t)draw_w, (uint16_t)draw_h, 0xF81F);
                    }
                } else if (targets[i].type == TARGET_HEAVY) {
                    uint32_t color = 0xF800; // 1 HP (Red)
                    if (targets[i].hp == 3) {
                        color = 0x07E0; // 3 HP (Green)
                    } else if (targets[i].hp == 2) {
                        color = 0xFFE0; // 2 HP (Yellow/Orange)
                    }

                    if (targets[i].flash_ticks > 0 && (targets[i].flash_ticks % 2 == 0)) {
                        color = 0xFFFF; // White flash
                    }
                    vg_draw_rectangle((uint16_t)targets[i].x, (uint16_t)targets[i].y, (uint16_t)targets[i].width, (uint16_t)targets[i].height, color);
                } else {
                    sprite_t current_frame = targets[i].anim.pixmaps[targets[i].anim.cur_pixamp];
                    draw_xpm(current_frame, (int)targets[i].x, (int)targets[i].y);
                }
            }
        }    
    }
}
