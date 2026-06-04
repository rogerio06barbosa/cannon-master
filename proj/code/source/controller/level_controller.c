#include "model/level.h"
#include "assets/assets.h"
#include "model/font.h"
#include <stdlib.h>
#include <math.h>

static double spawn_seconds_counter = 0.0;

void (reset_level_time)() {
    LevelState *ls = get_level_state();
    ls->time_left = 180;
}

void (decrement_level_time)() {
    LevelState *ls = get_level_state();
    if (ls->time_left > 0) {
        ls->time_left--;
    }
}

int (check_collision)(double x1, double y1, int w1, int h1, double x2, double y2, int w2, int h2) {
    return (x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2);
}

void (spawn_target)() {
    uint16_t screen_width = get_graphics_data()->vmi.XResolution;
    uint16_t screen_height = get_graphics_data()->vmi.YResolution;
    
    if (screen_width == 0) screen_width = 1280;
    if (screen_height == 0) screen_height = 1024;

    int min_x = 50;
    int max_x = screen_width - 100;
    int min_y = 150;
    int max_y = screen_height - 300;

    Target *targets = get_targets();

    for (int i = 0; i < MAX_TARGETS; i++) {
        if (!targets[i].active) {
            targets[i].active = true;
            targets[i].spawn_time = get_target_spawn_time();
            targets[i].dispawn_time = get_target_dispawn_time();
            targets[i].time_left = targets[i].dispawn_time;
            targets[i].width = 40;
            targets[i].height = 40;

            int attempts = 0;
            int collision;
            do {
                collision = 0;
                targets[i].x = (double)(rand() % (max_x - min_x + 1) + min_x);
                targets[i].y = (double)(rand() % (max_y - min_y + 1) + min_y);

                for (int j = 0; j < MAX_TARGETS; j++) {
                    if (i != j && targets[j].active) {
                        if (check_collision(targets[i].x, targets[i].y, targets[i].width, targets[i].height,
                                            targets[j].x, targets[j].y, targets[j].width, targets[j].height)) {
                            collision = 1;
                            break;
                        }
                    }
                }
                attempts++;
            } while (collision && attempts < 100);

            double angle = ((double)rand() / RAND_MAX) * 2.0 * M_PI;
            targets[i].vx = cos(angle);
            targets[i].vy = sin(angle);
            targets[i].speed = get_target_speed();
            break;
        }
    }
}

void (reset_targets)() {
    Target *targets = get_targets();

    for (int i = 0; i < MAX_TARGETS; i++) {
        targets[i].active = 0;
    }

    spawn_seconds_counter = 0.0;
    spawn_target();
}

void (update_targets)() {
    uint16_t screen_width = get_graphics_data()->vmi.XResolution;
    uint16_t screen_height = get_graphics_data()->vmi.YResolution;
    if (screen_width == 0) screen_width = 1280;
    if (screen_height == 0) screen_height = 1024;

    int left_bound = 50;
    int right_bound = screen_width - 50;
    int top_bound = 150;
    int bottom_bound = screen_height - 300;

    Target *targets = get_targets();

    // 1. Move active targets (60Hz)
    for (int i = 0; i < MAX_TARGETS; i++) {
        if (targets[i].active) {
            targets[i].x += targets[i].vx * targets[i].speed;
            targets[i].y += targets[i].vy * targets[i].speed;
        }
    }

    // 2. Resolve target-to-target collisions (60Hz)
    for (int i = 0; i < MAX_TARGETS; i++) {
        if (!targets[i].active) continue;
        for (int j = i + 1; j < MAX_TARGETS; j++) {
            if (!targets[j].active) continue;
            if (check_collision(targets[i].x, targets[i].y, targets[i].width, targets[i].height,
                                targets[j].x, targets[j].y, targets[j].width, targets[j].height)) {
                // Swap velocities
                double temp_vx = targets[i].vx;
                targets[i].vx = targets[j].vx;
                targets[j].vx = temp_vx;

                double temp_vy = targets[i].vy;
                targets[i].vy = targets[j].vy;
                targets[j].vy = temp_vy;

                double temp_speed = targets[i].speed;
                targets[i].speed = targets[j].speed;
                targets[j].speed = temp_speed;

                // Move them one step to resolve overlap
                targets[i].x += targets[i].vx * targets[i].speed;
                targets[i].y += targets[i].vy * targets[i].speed;
                targets[j].x += targets[j].vx * targets[j].speed;
                targets[j].y += targets[j].vy * targets[j].speed;
            }
        }
    }

    // 3. Resolve wall collisions (60Hz)
    for (int i = 0; i < MAX_TARGETS; i++) {
        if (targets[i].active) {
            if (targets[i].x < left_bound) {
                targets[i].x = left_bound;
                targets[i].vx = -targets[i].vx;
            }
            else if (targets[i].x + targets[i].width > right_bound) {
                targets[i].x = right_bound - targets[i].width;
                targets[i].vx = -targets[i].vx;
            }

            if (targets[i].y < top_bound) {
                targets[i].y = top_bound;
                targets[i].vy = -targets[i].vy;
            }
            else if (targets[i].y + targets[i].height > bottom_bound) {
                targets[i].y = bottom_bound - targets[i].height;
                targets[i].vy = -targets[i].vy;
            }
        }
    }

    // 4. Decrement lifespan and handle spawning (every tick/frame using time delta)
    double time_delta = 1.0 / sys_hz();

    for (int i = 0; i < MAX_TARGETS; i++) {
        if (targets[i].active) {
            targets[i].time_left -= time_delta;
            if (targets[i].time_left <= 0.0) {
                targets[i].active = 0;
            }
        }
    }

    spawn_seconds_counter += time_delta;
    if (spawn_seconds_counter >= get_target_spawn_time()) {
        spawn_target();
        spawn_seconds_counter = 0.0;
    }
}

void (reset_bullets)() {
    for (int i = 0; i < MAX_BULLETS; i++) {
        get_bullets()[i].active = 0;
    }
}

static double fire_cooldown = 0.0;

void (update_bullets)() {
    uint16_t screen_width = get_graphics_data()->vmi.XResolution;
    uint16_t screen_height = get_graphics_data()->vmi.YResolution;
    if (screen_width == 0) screen_width = 1280;
    if (screen_height == 0) screen_height = 1024;

    double time_delta = 1.0 / sys_hz();

    if (fire_cooldown > 0.0) {
        fire_cooldown -= time_delta;
    }

    Bullet *bullets = get_bullets();
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active) {
            bullets[i].x += bullets[i].vx;
            bullets[i].y += bullets[i].vy;

            bullets[i].anim_ticks++;
            if (bullets[i].anim_ticks > 5) {
                bullets[i].anim_ticks = 0;
                bullets[i].anim.cur_pixamp = (bullets[i].anim.cur_pixamp + 1) % bullets[i].anim.no_pixamps;
            }

            if (bullets[i].x < 0 || bullets[i].x > screen_width || 
                bullets[i].y < 0 || bullets[i].y > screen_height) {
                bullets[i].active = false;
            }
        }
    }
}

void (fire_cannon)() {
    if (fire_cooldown > 0.0) return;

    Bullet *bullets = get_bullets();
    LevelState *ls = get_level_state();

    for (int i = 0; i < MAX_BULLETS; i++) {
        if (!bullets[i].active) {
           bullets[i].active = true;

            double cx = 520.0 + (get_cannon1_sprite().img.width / 2.0);
            double cy = 730.0 + (get_cannon1_sprite().img.height / 2.0);
            
            double barrel_length = get_cannon1_sprite().img.width / 2.0; 
            bullets[i].x = cx + barrel_length * cos(ls->cannon_angle);
            bullets[i].y = cy + barrel_length * sin(ls->cannon_angle);

            double speed = 8.0; 
            bullets[i].vx = speed * cos(ls->cannon_angle);
            bullets[i].vy = speed * sin(ls->cannon_angle);

            bullets[i].anim = get_bullet_sprite(); 
            bullets[i].anim.cur_pixamp = 0;
            bullets[i].anim_ticks = 0;

            fire_cooldown = 0.4; 
            break;
        }
    }
}

/*
void (level_move_up)() {
    if (ms.selected == 0)
        ms.selected = LEVEL_OPTION_COUNT - 1;
    else
        ms.selected--;
}

void (level_move_down)() {
    ms.selected = (ms.selected + 1) % LEVEL_OPTION_COUNT;
}
*/
