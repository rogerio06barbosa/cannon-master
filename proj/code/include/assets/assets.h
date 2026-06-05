#ifndef _ASSETS_H_
#define _ASSETS_H_

#include <lcom/lcf.h>

#include "graphics.h" 

void load_all_assets();

sprite_t get_font_sprite();
sprite_t get_font_small_sprite();

sprite_t get_bg_menu_sprite();
sprite_t get_start_btn_sprite();
sprite_t get_controls_btn_sprite();
sprite_t get_exit_btn_sprite();
sprite_t get_start_btn_on_sprite();
sprite_t get_controls_btn_on_sprite();
sprite_t get_exit_btn_on_sprite();
sprite_t get_leaderboard_btn_sprite();
sprite_t get_leaderboard_btn_on_sprite();
sprite_t get_crosshair_sprite();

sprite_t get_home_btn_sprite();
sprite_t get_crosshair_sprite();
sprite_t get_cannon1_sprite();
sprite_t get_cannon2_sprite();
animated_sprite_t get_bullet_blue_sprite();
animated_sprite_t get_bullet_red_sprite();
animated_sprite_t get_asteroid_sprite();
animated_sprite_t get_moon_sprite();
animated_sprite_t get_explosion_sprite();
animated_sprite_t get_laser_sprite();

sprite_t get_continue_btn_sprite();
sprite_t get_continue_btn_on_sprite();

sprite_t get_menu_btn_sprite();
sprite_t get_menu_btn_on_sprite();
#endif
