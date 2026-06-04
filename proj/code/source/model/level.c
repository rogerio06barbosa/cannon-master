#include "model/level.h"
#include "assets/assets.h"
#include "model/font.h"
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static LevelState ls = { .selected = LEVEL_HOME, .time_left = 180 };
static Target targets[MAX_TARGETS];
static double spawn_seconds_counter = 0.0;
static double target_spawn_time = 1.5;
static double target_dispawn_time = 8.0;
static double target_speed = 2.0;

LevelState* (get_level_state)() {
    return &ls;
}

LevelOption (level_get_selected)() {
    return ls.selected;
}

void (reset_level_time)() {
    ls.time_left = 180;
}

void (decrement_level_time)() {
    if (ls.time_left > 0) {
        ls.time_left--;
    }
}

int (get_level_time)() {
    return ls.time_left;
}

Target* (get_targets)() {
    return targets;
}

static bool check_collision(double x1, double y1, int w1, int h1, double x2, double y2, int w2, int h2) {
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

    for (int i = 0; i < MAX_TARGETS; i++) {
        if (!targets[i].active) {
            targets[i].active = true;
            targets[i].spawn_time = target_spawn_time;
            targets[i].dispawn_time = target_dispawn_time;
            targets[i].time_left = targets[i].dispawn_time;
            targets[i].width = 40;
            targets[i].height = 40;

            int attempts = 0;
            bool collision;
            do {
                collision = false;
                targets[i].x = (double)(rand() % (max_x - min_x + 1) + min_x);
                targets[i].y = (double)(rand() % (max_y - min_y + 1) + min_y);

                for (int j = 0; j < MAX_TARGETS; j++) {
                    if (i != j && targets[j].active) {
                        if (check_collision(targets[i].x, targets[i].y, targets[i].width, targets[i].height,
                                            targets[j].x, targets[j].y, targets[j].width, targets[j].height)) {
                            collision = true;
                            break;
                        }
                    }
                }
                attempts++;
            } while (collision && attempts < 100);

            double angle = ((double)rand() / RAND_MAX) * 2.0 * M_PI;
            targets[i].vx = cos(angle);
            targets[i].vy = sin(angle);
            targets[i].speed = target_speed;
            break;
        }
    }
}

void (reset_targets)() {
    for (int i = 0; i < MAX_TARGETS; i++) {
        targets[i].active = false;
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
                targets[i].active = false;
            }
        }
    }

    spawn_seconds_counter += time_delta;
    if (spawn_seconds_counter >= target_spawn_time) {
        spawn_target();
        spawn_seconds_counter = 0.0;
    }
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
    for (int i = 0; i < MAX_TARGETS; i++) {
        if (targets[i].active) {
            vg_draw_rectangle((uint16_t)targets[i].x, (uint16_t)targets[i].y, targets[i].width, targets[i].height, 0xF800);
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

void draw_level(LevelOption selected, int mouse_x, int mouse_y) {
    memcpy(get_graphics_data()->double_buffer, get_bg_menu_sprite().pixmap, get_graphics_data()->vram_size);

    draw_xpm(get_home_btn_sprite(), 25, 50);

    char text[50]; 
    sprintf(text, "SCORE: 0"); 
    draw_string(get_font_small_sprite(), text, 150, 50);

    sprintf(text, "LEVEL 1"); 
    draw_string(get_font_small_sprite(), text, 550, 50);

    int minutes = ls.time_left / 60;
    int seconds = ls.time_left % 60;
    sprintf(text, "TIME: %02d:%02d", minutes, seconds); 
    draw_string(get_font_small_sprite(), text, 900, 50);

    int cannon_center_x = 520 + (get_cannon1_sprite().img.width / 2);
    int cannon_center_y = 730 + (get_cannon1_sprite().img.height / 2);
    draw_xpm_rotated(get_cannon1_sprite(), cannon_center_x, cannon_center_y, get_level_state()->cannon_angle);
    // draw_xpm(get_ball_sprite(), 530, 650);

    draw_targets();

    draw_xpm(get_crosshair_sprite(), mouse_x, mouse_y);
}
