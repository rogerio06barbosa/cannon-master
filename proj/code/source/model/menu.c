#include "model/menu.h"
#include "assets/assets.h"
#include "controller/state.h"
#include "model/font.h"
#include "model/level.h"
#include "controller/level_controller.h"
#include "model/leaderboard.h"

#include "serial_port.h"

static MenuState ms = { .current_submenu = SUBMENU_MAIN, .selected = 0 };
   
MenuState* (get_menu_state)() {
    return &ms;
}

void (menu_move_up)() {
    int max_opt = 4;
    if (ms.current_submenu == SUBMENU_MAIN) {
        max_opt = 4;
    } else if (ms.current_submenu == SUBMENU_SOLO) {
        max_opt = 4;
    }
    if (ms.selected == 0) {
        ms.selected = max_opt - 1;
    } else {
        ms.selected--;
    }
}

void (menu_move_down)() {
    int max_opt = 4;
    if (ms.current_submenu == SUBMENU_SOLO) {
        max_opt = 4;
    }
    ms.selected = (ms.selected + 1) % max_opt;
}

void (menu_select_option)(void *gs_void) {
    GameState *gs = (GameState *) gs_void;
    switch (ms.current_submenu) {
        case SUBMENU_MAIN:
            if (ms.selected == 0) { // Start
                ms.current_submenu = SUBMENU_PLAY;
                ms.selected = 0;
            } else if (ms.selected == 1) { // Controls
                ms.current_submenu = SUBMENU_CONTROLS;
                ms.selected = 0;
            } else if (ms.selected == 2) { // Exit
                gs->current_state = EXIT;
            } else if (ms.selected == 3) { // Leaderboard
                gs->current_state = LEADERBOARD;
            }
            break;
        case SUBMENU_CONTROLS:
            // Back
            ms.current_submenu = SUBMENU_MAIN;    
            break;
        case SUBMENU_PLAY:
            if (ms.selected == 0) { // Solo
                ms.current_submenu = SUBMENU_SOLO;
                ms.selected = 0;
            } else if (ms.selected == 1) { // 1vs1
                // Do nothing
            } else if (ms.selected == 2) { // Back
                ms.current_submenu = SUBMENU_MAIN;
                ms.selected = 0;
            }
            break;
        case SUBMENU_SOLO:
            if (ms.selected == 0) { // Level 1
                set_target_spawn_time(1.5);
                set_target_dispawn_time(8.0);
                set_target_speed(2.0);
                gs->current_state = LEVEL;
                reset_level_score();
                reset_level_time();
                reset_targets();
            } else if (ms.selected == 1) { // Level 2
                set_target_spawn_time(1.0);
                set_target_dispawn_time(5.0);
                set_target_speed(3.5);
                gs->current_state = LEVEL;
                reset_level_score();
                reset_level_time();
                reset_targets();
            } else if (ms.selected == 2) { // Level 3
                set_target_spawn_time(0.6);
                set_target_dispawn_time(1.5);
                set_target_speed(5.5);
                gs->current_state = LEVEL;
                reset_level_score();
                reset_level_time();
                reset_targets();
            } else if (ms.selected == 3) { // Back
                ms.current_submenu = SUBMENU_PLAY;
                ms.selected = 0;
            }
            break;
    }
}

void draw_menu_option(const char* text, uint16_t y, bool selected, uint16_t selected_color, uint16_t unselected_color) {
    char formatted_text[64];

    if (selected) {
        sprintf(formatted_text, "> %s <", text);
        draw_centered_string(formatted_text, y, selected_color);
    } else {
        sprintf(formatted_text, "%s", text);
        draw_centered_string(formatted_text, y, unselected_color);
    }
}

void draw_menu_option_small(const char* text, uint16_t y, bool selected, uint16_t selected_color, uint16_t unselected_color) {
    sprite_t font_sprite = get_font_small_sprite();
    int col = 16;
    int char_width = font_sprite.img.width / col;
    char formatted_text[64];
    uint16_t color;

    if (selected) {
        sprintf(formatted_text, "> %s <", text);
        color = selected_color;
    } else {
        sprintf(formatted_text, "%s", text);
        color = unselected_color;
    }

    int len = strlen(formatted_text);
    int text_w = len * char_width;
    int start_x = 640 - (text_w / 2);
    int x_curr = start_x;
    for (int i = 0; formatted_text[i] != '\0'; i++) {
        draw_char_color(font_sprite, formatted_text[i], x_curr, y, color);
        x_curr += char_width;
    }
}

void draw_menu() {
    memcpy(get_graphics_data()->double_buffer, get_bg_menu_sprite().pixmap, get_graphics_data()->vram_size);

    switch (ms.current_submenu) {
        case SUBMENU_MAIN:
            draw_centered_string("CANNON MASTER", 150, 0xFFFF);
            draw_xpm(ms.selected == 0 ? get_start_btn_on_sprite()    : get_start_btn_sprite(),    500, 350);
            draw_xpm(ms.selected == 1 ? get_controls_btn_on_sprite() : get_controls_btn_sprite(), 500, 500);
            draw_xpm(ms.selected == 2 ? get_exit_btn_on_sprite()     : get_exit_btn_sprite(),     500, 650);
            draw_menu_option_small("LEADERBOARD", 800, ms.selected == 3, 0xFFFF, 0xF800); // White selected, Red unselected
            break;
        case SUBMENU_PLAY:
            draw_centered_string("SELECT GAME MODE", 200, 0xD6BA);
            draw_menu_option("SOLO", 360, ms.selected == 0, 0x07FF, 0xB5B6);
            draw_menu_option("1VS1", 460, ms.selected == 1, 0x07FF, 0xB5B6);
            draw_menu_option("BACK", 560, ms.selected == 2, 0x07FF, 0xB5B6);
            break;
        case SUBMENU_CONTROLS:
            draw_centered_string("CONTROLS", 200, 0xFFFF);
            draw_string(get_font_small_sprite(), "WASD or Arrow Keys -> Navigate on Menu", 50, 350);
            draw_string(get_font_small_sprite(), "Mouse Movement -> Control Crosshair", 50, 450);
            draw_string(get_font_small_sprite(), "Mouse Left Button -> Fire Cannon", 50, 550);
            draw_menu_option("BACK", 650, true, 0x07FF, 0xB5B6);
            break;    
        case SUBMENU_SOLO:
            draw_centered_string("SELECT LEVEL", 200, 0xD6BA);
            draw_menu_option("LEVEL 1", 360, ms.selected == 0, 0x07FF, 0xB5B6);
            draw_menu_option("LEVEL 2", 440, ms.selected == 1, 0x07FF, 0xB5B6);
            draw_menu_option("LEVEL 3", 520, ms.selected == 2, 0x07FF, 0xB5B6);
            draw_menu_option("BACK",    600, ms.selected == 3, 0x07FF, 0xB5B6);
            break;
        case SUBMENU_WAIT_OPPONENT:
            draw_centered_string("MULTIPLAYER LOBBY", 150, 0xFFFF);        
            draw_centered_string("YOU: READY (WAITING)", 350, 0x07E0);
            draw_menu_option("BACK", 650, true);

            if (get_game_state()->opp_ready) {
                draw_centered_string("OPPONENT: READY!", 480, 0x07E0); 
                draw_centered_string("STARTING MATCH...", 600, 0xFFFF);
            } else {
                draw_centered_string("OPP: CONNECTING...", 480, 0xF800); 
            }
            break;    
    }
}
