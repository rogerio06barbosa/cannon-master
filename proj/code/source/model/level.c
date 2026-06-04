#include "model/level.h"
#include "assets/assets.h"
#include "model/font.h"

static LevelState ls = { .selected = LEVEL_HOME, .time_left = 180 };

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

    char text[50]; 
    sprintf(text, "SCORE: 0"); 
    draw_string(get_font_sprite(), text, 400, 50);

    sprintf(text, "LEVEL 1"); 
    draw_string(get_font_sprite(), text, 400, 150);

    int minutes = ls.time_left / 60;
    int seconds = ls.time_left % 60;
    sprintf(text, "TIME: %02d:%02d", minutes, seconds); 
    draw_string(get_font_sprite(), text, 400, 250);

    draw_xpm(get_home_btn_sprite(), 25, 50);

    draw_xpm(get_cannon1_sprite(), 460, 720);
    draw_xpm(get_ball_sprite(), 525, 650);
    draw_xpm(get_crosshair_sprite(), mouse_x, mouse_y);
}
