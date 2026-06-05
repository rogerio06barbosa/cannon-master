/**
 * @file assets.h
 * @brief Asset management and loading.
 * * Contains functions to load all game assets (sprites, fonts, backgrounds)
 * into memory and retrieve them for drawing.
 */

#ifndef _ASSETS_H_
#define _ASSETS_H_

#include <lcom/lcf.h>
#include "graphics.h" 

/**
 * @brief Loads all game assets (XPMs) into memory.
 */
void load_all_assets();

/** @brief Gets the normal font sprite. */
sprite_t get_font_sprite();
/** @brief Gets the small font sprite. */
sprite_t get_font_small_sprite();

/** @brief Gets the menu background sprite. */
sprite_t get_bg_menu_sprite();
/** @brief Gets the start button sprite. */
sprite_t get_start_btn_sprite();
/** @brief Gets the controls button sprite. */
sprite_t get_controls_btn_sprite();
/** @brief Gets the exit button sprite. */
sprite_t get_exit_btn_sprite();
/** @brief Gets the start button sprite (highlighted/on). */
sprite_t get_start_btn_on_sprite();
/** @brief Gets the controls button sprite (highlighted/on). */
sprite_t get_controls_btn_on_sprite();
/** @brief Gets the exit button sprite (highlighted/on). */
sprite_t get_exit_btn_on_sprite();
sprite_t get_leaderboard_btn_sprite();
sprite_t get_leaderboard_btn_on_sprite();

/** @brief Gets the home button sprite. */
sprite_t get_home_btn_sprite();
/** @brief Gets the crosshair sprite. */
sprite_t get_crosshair_sprite();
/** @brief Gets the player's cannon sprite. */
sprite_t get_cannon1_sprite();
/** @brief Gets the opponent's cannon sprite. */
sprite_t get_cannon2_sprite();

/** @brief Gets the blue bullet animated sprite. */
animated_sprite_t get_bullet_blue_sprite();
/** @brief Gets the red bullet animated sprite. */
animated_sprite_t get_bullet_red_sprite();
/** @brief Gets the asteroid animated sprite. */
animated_sprite_t get_asteroid_sprite();
/** @brief Gets the moon animated sprite. */
animated_sprite_t get_moon_sprite();
/** @brief Gets the explosion animated sprite. */
animated_sprite_t get_explosion_sprite();
/** @brief Gets the laser/walker animated sprite. */
animated_sprite_t get_laser_sprite();

/** @brief Gets the continue button sprite. */
sprite_t get_continue_btn_sprite();
/** @brief Gets the continue button sprite (highlighted/on). */
sprite_t get_continue_btn_on_sprite();

/** @brief Gets the menu button sprite. */
sprite_t get_menu_btn_sprite();
/** @brief Gets the menu button sprite (highlighted/on). */
sprite_t get_menu_btn_on_sprite();

#endif /* _ASSETS_H_ */
