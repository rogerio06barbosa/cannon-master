#include "model/level.h"
#include "assets/assets.h"
#include "model/font.h"

static LevelState ls = { .selected = LEVEL_HOME };

LevelState* (get_level_state)() {
    return &ls;
}

LevelOption (level_get_selected)() {
    return ls.selected;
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
    draw_xpm(get_bg_menu_sprite(), 0, 0);

    char text[50]; 
    sprintf(text, "SCORE: 0"); 
    draw_string(get_font_sprite(), text, 400, 50);

    sprintf(text, "LEVEL 1"); 
    draw_string(get_font_sprite(), text, 400, 150);

    sprintf(text, "TIME: 03:00"); 
    draw_string(get_font_sprite(), text, 400, 250);

    draw_xpm(get_home_btn_sprite(), 25, 50);

    draw_xpm(get_cannon1_sprite(), 460, 720);
    draw_xpm(get_ball_sprite(), 525, 650);
    draw_xpm(get_crosshair_sprite(), mouse_x, mouse_y);
}
