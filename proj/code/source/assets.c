#include "assets/assets.h"
#include "assets/background.xpm" 
#include "assets/start_button.xpm" 
#include "assets/controls_button.xpm" 
#include "assets/exit_button.xpm" 
#include "assets/start_button_on.xpm" 
#include "assets/controls_button_on.xpm" 
#include "assets/exit_button_on.xpm" 
#include "assets/crosshair.xpm"

static sprite_t bg;
static sprite_t start_btn;
static sprite_t controls_btn;
static sprite_t exit_btn;
static sprite_t start_btn_on;
static sprite_t controls_btn_on;
static sprite_t exit_btn_on;
static sprite_t crosshair;
void load_all_assets() {
    bg.pixmap = xpm_load((xpm_map_t) background_xpm, XPM_5_6_5, &bg.img);
    start_btn.pixmap = xpm_load((xpm_map_t) start_button_xpm, XPM_5_6_5, &start_btn.img);
    controls_btn.pixmap = xpm_load((xpm_map_t) controls_button_xpm, XPM_5_6_5, &controls_btn.img);
    exit_btn.pixmap = xpm_load((xpm_map_t) exit_button_xpm, XPM_5_6_5, &exit_btn.img);
    start_btn_on.pixmap = xpm_load((xpm_map_t) start_button_on_xpm, XPM_5_6_5, &start_btn_on.img);
    controls_btn_on.pixmap = xpm_load((xpm_map_t) controls_button_on_xpm, XPM_5_6_5, &controls_btn_on.img);
    exit_btn_on.pixmap = xpm_load((xpm_map_t) exit_button_on_xpm, XPM_5_6_5, &exit_btn_on.img);
    crosshair.pixmap = xpm_load((xpm_map_t) crosshair_xpm, XPM_5_6_5, &crosshair.img);
}

sprite_t get_bg_sprite() { return bg; }
sprite_t get_start_btn_sprite() { return start_btn; }
sprite_t get_controls_btn_sprite() { return controls_btn; }
sprite_t get_exit_btn_sprite() { return exit_btn; }
sprite_t get_start_btn_on_sprite() { return start_btn_on; }
sprite_t get_controls_btn_on_sprite() { return controls_btn_on; }
sprite_t get_exit_btn_on_sprite() { return exit_btn_on; }
sprite_t get_crosshair_sprite() {return crosshair;}
