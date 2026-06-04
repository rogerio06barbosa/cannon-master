#include "model/level_view.h"
#include "model/font.h"
#include "assets/assets.h"

#include <math.h>

void draw_level(LevelOption selected, int mouse_x, int mouse_y) {
    LevelState *ls = get_level_state();

    memcpy(get_graphics_data()->double_buffer, get_bg_menu_sprite().pixmap, get_graphics_data()->vram_size);

    draw_xpm(get_home_btn_sprite(), 25, 50);

    char text[50]; 
    sprintf(text, "SCORE: 0"); 
    draw_string(get_font_small_sprite(), text, 150, 50);

    sprintf(text, "LEVEL 1"); 
    draw_string(get_font_small_sprite(), text, 550, 50);

    int minutes = ls->time_left / 60;
    int seconds = ls->time_left % 60;
    sprintf(text, "TIME: %02d:%02d", minutes, seconds); 
    draw_string(get_font_small_sprite(), text, 900, 50);

    int cannon_center_x = 520 + (get_cannon1_sprite().img.width / 2);
    int cannon_center_y = 730 + (get_cannon1_sprite().img.height / 2);
    draw_xpm_rotated(get_cannon1_sprite(), cannon_center_x, cannon_center_y, get_level_state()->cannon_angle);
    
    Bullet *bullets = get_bullets();
    for (int i = 0; i < MAX_BULLETS; i++) {
        if (bullets[i].active) {
            sprite_t current_frame = bullets[i].anim.pixmaps[bullets[i].anim.cur_pixamp];
            double bullet_angle = atan2(bullets[i].vy, bullets[i].vx);
            draw_xpm_rotated(current_frame, (int)bullets[i].x, (int)bullets[i].y, bullet_angle);
        }
    }

    draw_targets();

    draw_xpm(get_crosshair_sprite(), mouse_x, mouse_y);
}

void (draw_targets)() {
    Target *targets = get_targets();

    for (int i = 0; i < MAX_TARGETS; i++) {
        if (targets[i].active) {
            vg_draw_rectangle((uint16_t)targets[i].x, (uint16_t)targets[i].y, targets[i].width, targets[i].height, 0xF800);
        }
    }
}
