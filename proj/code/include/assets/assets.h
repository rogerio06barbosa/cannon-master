#ifndef _ASSETS_H_
#define _ASSETS_H_

#include <lcom/lcf.h>

#include "graphics.h" 

void load_all_assets();

sprite_t get_bg_sprite();
sprite_t get_start_btn_sprite();
sprite_t get_controls_btn_sprite();
sprite_t get_exit_btn_sprite();
sprite_t get_start_btn_on_sprite();
sprite_t get_controls_btn_on_sprite();
sprite_t get_exit_btn_on_sprite();
sprite_t get_crosshair_sprite();

#endif
