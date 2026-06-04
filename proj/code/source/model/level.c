#include "model/level.h"
#include "assets/assets.h"
#include "model/font.h"
#include <stdlib.h>

static LevelState ls = { .selected = LEVEL_HOME, .time_left = 180 };
static Target targets[MAX_TARGETS];
static int spawn_seconds_counter = 0;
static int target_spawn_time = 3;
static int target_dispawn_time = 5;
static int target_speed = 1;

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

static uint32_t tick_counter = 0;

void (spawn_target)() {
    uint16_t screen_width = get_graphics_data()->vmi.XResolution;
    uint16_t screen_height = get_graphics_data()->vmi.YResolution;
    
    if (screen_width == 0) screen_width = 1280;
    if (screen_height == 0) screen_height = 1024;

    int min_x = 50;
    int max_x = screen_width - 100;
    int min_y = 150;
    int max_y = screen_height - 450;

    for (int i = 0; i < MAX_TARGETS; i++) {
        if (!targets[i].active) {
            targets[i].active = true;
            targets[i].spawn_time = target_spawn_time;
            targets[i].dispawn_time = target_dispawn_time;
            targets[i].time_left = targets[i].dispawn_time;
            targets[i].width = 40;
            targets[i].height = 40;
            targets[i].x = rand() % (max_x - min_x + 1) + min_x;
            targets[i].y = rand() % (max_y - min_y + 1) + min_y;
            targets[i].vx = (rand() % 2 == 0) ? 1 : -1;
            targets[i].vy = (rand() % 2 == 0) ? 1 : -1;
            targets[i].speed = target_speed;
            break;
        }
    }
}

void (reset_targets)() {
    for (int i = 0; i < MAX_TARGETS; i++) {
        targets[i].active = false;
    }
    spawn_seconds_counter = 0;
    tick_counter = 0;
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
    int bottom_bound = screen_height - 450;

    // 1. Move active targets and bounce them off borders (60Hz)
    for (int i = 0; i < MAX_TARGETS; i++) {
        if (targets[i].active) {
            targets[i].x += targets[i].vx * targets[i].speed;
            targets[i].y += targets[i].vy * targets[i].speed;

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

    // 2. Decrement lifespan and handle spawning (1Hz)
    tick_counter++;
    if (tick_counter >= sys_hz()) {
        tick_counter = 0;

        for (int i = 0; i < MAX_TARGETS; i++) {
            if (targets[i].active) {
                targets[i].time_left--;
                if (targets[i].time_left <= 0) {
                    targets[i].active = false;
                }
            }
        }

        spawn_seconds_counter++;
        if (spawn_seconds_counter >= target_spawn_time) {
            spawn_target();
            spawn_seconds_counter = 0;
        }
    }
}

void (set_target_spawn_time)(int seconds) {
    target_spawn_time = seconds;
}

void (set_target_dispawn_time)(int seconds) {
    target_dispawn_time = seconds;
}

void (set_target_speed)(int speed) {
    target_speed = speed;
}

int (get_target_spawn_time)() {
    return target_spawn_time;
}

int (get_target_dispawn_time)() {
    return target_dispawn_time;
}

int (get_target_speed)() {
    return target_speed;
}

void (draw_targets)() {
    for (int i = 0; i < MAX_TARGETS; i++) {
        if (targets[i].active) {
            vg_draw_rectangle(targets[i].x, targets[i].y, targets[i].width, targets[i].height, 0xF800);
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
