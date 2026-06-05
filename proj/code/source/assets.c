#include "assets/assets.h"

#include "assets/fonts/font.xpm"
#include "assets/fonts/font_small.xpm"

#include "assets/backgrounds/background_menu2.xpm" 
#include "assets/buttons/start_button.xpm" 
#include "assets/buttons/controls_button.xpm" 
#include "assets/buttons/exit_button.xpm" 
#include "assets/buttons/start_button_on.xpm" 
#include "assets/buttons/controls_button_on.xpm" 
#include "assets/buttons/exit_button_on.xpm" 

#include "assets/buttons/home.xpm" 
#include "assets/cannon/cannon1.xpm" 
#include "assets/crosshair/crosshair.xpm"
#include "assets/bullets/bullet_red1.xpm"
#include "assets/bullets/bullet_red2.xpm"
#include "assets/bullets/bullet_red3.xpm"
#include "assets/bullets/bullet_red4.xpm"

#include "assets/buttons/continue_button.xpm"
#include "assets/buttons/continue_button_on.xpm"

#include "assets/buttons/menu_button.xpm"
#include "assets/buttons/menu_button_on.xpm"

static sprite_t font;
static sprite_t font_small;

static sprite_t bg_menu;
static sprite_t start_btn;
static sprite_t controls_btn;
static sprite_t exit_btn;
static sprite_t start_btn_on;
static sprite_t controls_btn_on;
static sprite_t exit_btn_on;

static sprite_t home_btn;
static sprite_t crosshair;
static sprite_t cannon1;
static animated_sprite_t bullet;

static sprite_t continue_btn;
static sprite_t continue_btn_on;

static sprite_t menu_btn;
static sprite_t menu_btn_on;

void load_all_assets() {
    font.pixmap = xpm_load((xpm_map_t) font_xpm, XPM_5_6_5, &font.img);
    font_small.pixmap = xpm_load((xpm_map_t) font_small_xpm, XPM_5_6_5, &font_small.img);
    
    bg_menu.pixmap = xpm_load((xpm_map_t) background_menu2_xpm, XPM_5_6_5, &bg_menu.img);
    start_btn.pixmap = xpm_load((xpm_map_t) start_button_xpm, XPM_5_6_5, &start_btn.img);
    controls_btn.pixmap = xpm_load((xpm_map_t) controls_button_xpm, XPM_5_6_5, &controls_btn.img);
    exit_btn.pixmap = xpm_load((xpm_map_t) exit_button_xpm, XPM_5_6_5, &exit_btn.img);
    start_btn_on.pixmap = xpm_load((xpm_map_t) start_button_on_xpm, XPM_5_6_5, &start_btn_on.img);
    controls_btn_on.pixmap = xpm_load((xpm_map_t) controls_button_on_xpm, XPM_5_6_5, &controls_btn_on.img);
    exit_btn_on.pixmap = xpm_load((xpm_map_t) exit_button_on_xpm, XPM_5_6_5, &exit_btn_on.img);

    home_btn.pixmap = xpm_load((xpm_map_t) home_xpm, XPM_5_6_5, &home_btn.img);
    crosshair.pixmap = xpm_load((xpm_map_t) crosshair_xpm, XPM_5_6_5, &crosshair.img);
    cannon1.pixmap = xpm_load((xpm_map_t) cannon1_xpm, XPM_5_6_5, &cannon1.img);
    
    bullet.no_pixamps = 4; 
    bullet.cur_pixamp = 0;
    bullet.x = 0;
    bullet.y = 0;
    bullet.pixmaps[0].pixmap = xpm_load((xpm_map_t) bullet_red4_xpm, XPM_5_6_5, &bullet.pixmaps[0].img);
    bullet.pixmaps[1].pixmap = xpm_load((xpm_map_t) bullet_red3_xpm, XPM_5_6_5, &bullet.pixmaps[1].img);
    bullet.pixmaps[2].pixmap = xpm_load((xpm_map_t) bullet_red2_xpm, XPM_5_6_5, &bullet.pixmaps[2].img);
    bullet.pixmaps[3].pixmap = xpm_load((xpm_map_t) bullet_red1_xpm, XPM_5_6_5, &bullet.pixmaps[3].img);

    continue_btn.pixmap = xpm_load((xpm_map_t) continue_button_xpm, XPM_5_6_5, &continue_btn.img);
    continue_btn_on.pixmap = xpm_load((xpm_map_t) continue_button_on_xpm, XPM_5_6_5, &continue_btn_on.img);
    menu_btn.pixmap = xpm_load((xpm_map_t) menu_button_xpm, XPM_5_6_5, &menu_btn.img);
    menu_btn_on.pixmap = xpm_load((xpm_map_t) menu_button_on_xpm, XPM_5_6_5, &menu_btn_on.img);
}

sprite_t get_font_sprite() { return font; }
sprite_t get_font_small_sprite() { return font_small; }

sprite_t get_bg_menu_sprite() { return bg_menu; }
sprite_t get_start_btn_sprite() { return start_btn; }
sprite_t get_controls_btn_sprite() { return controls_btn; }
sprite_t get_exit_btn_sprite() { return exit_btn; }
sprite_t get_start_btn_on_sprite() { return start_btn_on; }
sprite_t get_controls_btn_on_sprite() { return controls_btn_on; }
sprite_t get_exit_btn_on_sprite() { return exit_btn_on; }

sprite_t get_home_btn_sprite() { return home_btn; }
sprite_t get_crosshair_sprite() { return crosshair; }
sprite_t get_cannon1_sprite() { return cannon1; }
animated_sprite_t get_bullet_sprite() { return bullet; }

sprite_t get_continue_btn_sprite() { return continue_btn;}
sprite_t get_continue_btn_on_sprite() { return continue_btn_on; }
sprite_t get_menu_btn_sprite() { return menu_btn;}
sprite_t get_menu_btn_on_sprite() { return menu_btn_on; }
