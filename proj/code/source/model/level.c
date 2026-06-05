#include "model/level.h"
#include "assets/assets.h"
#include "model/font.h"
#include <stdlib.h>
#include <math.h>

static LevelState ls = { .selected = LEVEL_HOME, .time_left = 180, .score = 0};
static Target targets[MAX_TARGETS];
static double target_spawn_time = 1.5;
static double target_dispawn_time = 8.0;
static double target_speed = 2.0;
static Bullet list_bullets[MAX_BULLETS];

LevelState* (get_level_state)() {
    return &ls;
}

LevelOption (level_get_selected)() {
    return ls.selected;
}

int (get_level_time)() {
    return ls.time_left;
}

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

void (draw_level)(LevelOption selected, int mouse_x, int mouse_y) {
    LevelState *ls = get_level_state();

    memcpy(get_graphics_data()->double_buffer, get_bg_menu_sprite().pixmap, get_graphics_data()->vram_size);

    draw_xpm(get_home_btn_sprite(), 25, 50);

    char text[50]; 
    sprintf(text, "SCORE: %d", ls->score);
    draw_string(get_font_small_sprite(), text, 150, 50);

    sprintf(text, ls->is_multiplayer ? "MODE: 1vs1" : "LEVEL %d", ls->level); 
    draw_string(get_font_small_sprite(), text, 535, 50);

    int minutes = ls->time_left / 60;
    int seconds = ls->time_left % 60;
    sprintf(text, "TIME: %02d:%02d", minutes, seconds); 
    draw_string(get_font_small_sprite(), text, 900, 50);

    if (!ls->is_multiplayer) {
        int cannon_center_x = 520 + (get_cannon1_sprite().img.width / 2);
        int cannon_center_y = 730 + (get_cannon1_sprite().img.height / 2);
        draw_xpm_rotated(get_cannon1_sprite(), cannon_center_x, cannon_center_y, get_level_state()->cannon_angle);
    }
    else {
        sprintf(text, "P2 SCORE: %d", ls->score_opp);
        draw_string(get_font_small_sprite(), text, 900, 90);

        int my_x  = (ls->player_id == 1) ? 320 : 720;
        int opp_x = (ls->player_id == 1) ? 720 : 320;

        int cannon1_x = my_x + (get_cannon1_sprite().img.width / 2);
        int cannon1_y = 730 + (get_cannon1_sprite().img.height / 2);
        draw_xpm_rotated(get_cannon1_sprite(), cannon1_x, cannon1_y, ls->cannon_angle);

        int cannon2_x = opp_x + (get_cannon2_sprite().img.width / 2);
        int cannon2_y = 730 + (get_cannon2_sprite().img.height / 2);
        draw_xpm_rotated(get_cannon2_sprite(), cannon2_x, cannon2_y, ls->cannon_angle_opp);
    }

    draw_bullets();
    draw_targets();
    draw_xpm(get_crosshair_sprite(), mouse_x, mouse_y);
}
