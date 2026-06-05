#include "assets/assets.h"

#include "assets/fonts/font.xpm"
#include "assets/fonts/font_small.xpm"

#include "assets/backgrounds/background_menu2.xpm" 
#include "assets/buttons/start_button.xpm" 
#include "assets/buttons/controls_button.xpm" 
#include "assets/buttons/exit_button.xpm" 
#include "assets/buttons/menu_button.xpm"
#include "assets/buttons/continue_button.xpm"
#include "assets/buttons/continue_button_on.xpm"
#include "assets/buttons/menu_button_on.xpm"
#include "assets/buttons/start_button_on.xpm" 
#include "assets/buttons/controls_button_on.xpm" 
#include "assets/buttons/exit_button_on.xpm" 
#include "assets/buttons/leaderboard_button.xpm"
#include "assets/buttons/leaderboard_button_on.xpm"

#include "assets/buttons/home.xpm" 
#include "assets/cannon/cannon1.xpm" 
#include "assets/cannon/cannon2.xpm" 
#include "assets/crosshair/crosshair.xpm"
#include "assets/bullets/bullet_blue1.xpm"
#include "assets/bullets/bullet_blue2.xpm"
#include "assets/bullets/bullet_blue3.xpm"
#include "assets/bullets/bullet_blue4.xpm"
#include "assets/bullets/bullet_red1.xpm"
#include "assets/bullets/bullet_red2.xpm"
#include "assets/bullets/bullet_red3.xpm"
#include "assets/bullets/bullet_red4.xpm"

#include "assets/targets/asteroid1.xpm"
#include "assets/targets/asteroid2.xpm"
#include "assets/targets/asteroid3.xpm"
#include "assets/targets/asteroid4.xpm"
#include "assets/targets/asteroid5.xpm"
#include "assets/targets/asteroid6.xpm"
#include "assets/targets/asteroid7.xpm"
#include "assets/targets/moon1.xpm"
#include "assets/targets/moon2.xpm"
#include "assets/targets/moon3.xpm"
#include "assets/targets/moon4.xpm"
#include "assets/targets/moon5.xpm"
#include "assets/targets/moon6.xpm"
#include "assets/targets/moon7.xpm"
#include "assets/targets/moon8.xpm"
#include "assets/targets/moon9.xpm"
#include "assets/targets/moon10.xpm"
#include "assets/targets/moon11.xpm"
#include "assets/targets/moon12.xpm"
#include "assets/targets/moon13.xpm"
#include "assets/targets/moon14.xpm"
#include "assets/targets/moon15.xpm"
#include "assets/targets/moon16.xpm"
#include "assets/targets/moon17.xpm"
#include "assets/targets/moon18.xpm"
#include "assets/targets/moon19.xpm"
#include "assets/targets/explosion1.xpm"
#include "assets/targets/explosion2.xpm"
#include "assets/targets/explosion3.xpm"
#include "assets/targets/explosion4.xpm"
#include "assets/targets/explosion5.xpm"
#include "assets/targets/explosion6.xpm"
#include "assets/targets/explosion7.xpm"
#include "assets/targets/laser1.xpm"
#include "assets/targets/laser2.xpm"
#include "assets/targets/laser3.xpm"

static sprite_t font;
static sprite_t font_small;

static sprite_t bg_menu;
static sprite_t start_btn;
static sprite_t controls_btn;
static sprite_t exit_btn;
static sprite_t start_btn_on;
static sprite_t controls_btn_on;
static sprite_t exit_btn_on;
static sprite_t leaderboard_btn;
static sprite_t leaderboard_btn_on;

static sprite_t home_btn;
static sprite_t crosshair;
static sprite_t cannon1;
static sprite_t cannon2;
static animated_sprite_t bullet_blue;
static animated_sprite_t bullet_red;
static animated_sprite_t asteroid;
static animated_sprite_t moon;
static animated_sprite_t explosion;
static animated_sprite_t laser;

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
    leaderboard_btn.pixmap = xpm_load((xpm_map_t) leaderboard_button_xpm, XPM_5_6_5, &leaderboard_btn.img);
    leaderboard_btn_on.pixmap = xpm_load((xpm_map_t) leaderboard_button_on_xpm, XPM_5_6_5, &leaderboard_btn_on.img);

    home_btn.pixmap = xpm_load((xpm_map_t) home_xpm, XPM_5_6_5, &home_btn.img);
    crosshair.pixmap = xpm_load((xpm_map_t) crosshair_xpm, XPM_5_6_5, &crosshair.img);
    cannon1.pixmap = xpm_load((xpm_map_t) cannon1_xpm, XPM_5_6_5, &cannon1.img);
    cannon2.pixmap = xpm_load((xpm_map_t) cannon2_xpm, XPM_5_6_5, &cannon2.img);

    bullet_blue.no_pixamps = 4; 
    bullet_blue.cur_pixamp = 0;
    bullet_blue.x = 0;
    bullet_blue.y = 0;
    bullet_blue.pixmaps = (sprite_t*) malloc(bullet_blue.no_pixamps * sizeof(sprite_t));
    bullet_blue.pixmaps[0].pixmap = xpm_load((xpm_map_t) bullet_blue4_xpm, XPM_5_6_5, &bullet_blue.pixmaps[0].img);
    bullet_blue.pixmaps[1].pixmap = xpm_load((xpm_map_t) bullet_blue3_xpm, XPM_5_6_5, &bullet_blue.pixmaps[1].img);
    bullet_blue.pixmaps[2].pixmap = xpm_load((xpm_map_t) bullet_blue2_xpm, XPM_5_6_5, &bullet_blue.pixmaps[2].img);
    bullet_blue.pixmaps[3].pixmap = xpm_load((xpm_map_t) bullet_blue1_xpm, XPM_5_6_5, &bullet_blue.pixmaps[3].img);

    bullet_red.no_pixamps = 4; 
    bullet_red.cur_pixamp = 0;
    bullet_red.x = 0;
    bullet_red.y = 0;
    bullet_red.pixmaps = (sprite_t*) malloc(bullet_red.no_pixamps * sizeof(sprite_t));
    bullet_red.pixmaps[0].pixmap = xpm_load((xpm_map_t) bullet_red4_xpm, XPM_5_6_5, &bullet_red.pixmaps[0].img);
    bullet_red.pixmaps[1].pixmap = xpm_load((xpm_map_t) bullet_red3_xpm, XPM_5_6_5, &bullet_red.pixmaps[1].img);
    bullet_red.pixmaps[2].pixmap = xpm_load((xpm_map_t) bullet_red2_xpm, XPM_5_6_5, &bullet_red.pixmaps[2].img);
    bullet_red.pixmaps[3].pixmap = xpm_load((xpm_map_t) bullet_red1_xpm, XPM_5_6_5, &bullet_red.pixmaps[3].img);

    asteroid.no_pixamps = 7; 
    asteroid.cur_pixamp = 0;
    asteroid.x = 0;
    asteroid.y = 0;
    asteroid.pixmaps = (sprite_t*) malloc(asteroid.no_pixamps * sizeof(sprite_t));
    asteroid.pixmaps[0].pixmap = xpm_load((xpm_map_t) asteroid1_xpm, XPM_5_6_5, &asteroid.pixmaps[0].img);
    asteroid.pixmaps[1].pixmap = xpm_load((xpm_map_t) asteroid2_xpm, XPM_5_6_5, &asteroid.pixmaps[1].img);
    asteroid.pixmaps[2].pixmap = xpm_load((xpm_map_t) asteroid3_xpm, XPM_5_6_5, &asteroid.pixmaps[2].img);
    asteroid.pixmaps[3].pixmap = xpm_load((xpm_map_t) asteroid4_xpm, XPM_5_6_5, &asteroid.pixmaps[3].img);
    asteroid.pixmaps[4].pixmap = xpm_load((xpm_map_t) asteroid5_xpm, XPM_5_6_5, &asteroid.pixmaps[4].img);
    asteroid.pixmaps[5].pixmap = xpm_load((xpm_map_t) asteroid6_xpm, XPM_5_6_5, &asteroid.pixmaps[5].img);
    asteroid.pixmaps[6].pixmap = xpm_load((xpm_map_t) asteroid7_xpm, XPM_5_6_5, &asteroid.pixmaps[6].img);

    
    moon.no_pixamps = 19; 
    moon.cur_pixamp = 0;
    moon.x = 0;
    moon.y = 0;
    moon.pixmaps = (sprite_t*) malloc(moon.no_pixamps * sizeof(sprite_t));
    moon.pixmaps[0].pixmap = xpm_load((xpm_map_t) moon1_xpm, XPM_5_6_5, &moon.pixmaps[0].img);
    moon.pixmaps[1].pixmap = xpm_load((xpm_map_t) moon2_xpm, XPM_5_6_5, &moon.pixmaps[1].img);
    moon.pixmaps[2].pixmap = xpm_load((xpm_map_t) moon3_xpm, XPM_5_6_5, &moon.pixmaps[2].img);
    moon.pixmaps[3].pixmap = xpm_load((xpm_map_t) moon4_xpm, XPM_5_6_5, &moon.pixmaps[3].img);
    moon.pixmaps[4].pixmap = xpm_load((xpm_map_t) moon5_xpm, XPM_5_6_5, &moon.pixmaps[4].img);
    moon.pixmaps[5].pixmap = xpm_load((xpm_map_t) moon6_xpm, XPM_5_6_5, &moon.pixmaps[5].img);
    moon.pixmaps[6].pixmap = xpm_load((xpm_map_t) moon7_xpm, XPM_5_6_5, &moon.pixmaps[6].img);
    moon.pixmaps[7].pixmap = xpm_load((xpm_map_t) moon8_xpm, XPM_5_6_5, &moon.pixmaps[7].img);
    moon.pixmaps[8].pixmap = xpm_load((xpm_map_t) moon9_xpm, XPM_5_6_5, &moon.pixmaps[8].img);
    moon.pixmaps[9].pixmap = xpm_load((xpm_map_t) moon10_xpm, XPM_5_6_5, &moon.pixmaps[9].img);
    moon.pixmaps[10].pixmap = xpm_load((xpm_map_t) moon11_xpm, XPM_5_6_5, &moon.pixmaps[10].img);
    moon.pixmaps[11].pixmap = xpm_load((xpm_map_t) moon12_xpm, XPM_5_6_5, &moon.pixmaps[11].img);
    moon.pixmaps[12].pixmap = xpm_load((xpm_map_t) moon13_xpm, XPM_5_6_5, &moon.pixmaps[12].img);
    moon.pixmaps[13].pixmap = xpm_load((xpm_map_t) moon14_xpm, XPM_5_6_5, &moon.pixmaps[13].img);
    moon.pixmaps[14].pixmap = xpm_load((xpm_map_t) moon15_xpm, XPM_5_6_5, &moon.pixmaps[14].img);
    moon.pixmaps[15].pixmap = xpm_load((xpm_map_t) moon16_xpm, XPM_5_6_5, &moon.pixmaps[15].img);
    moon.pixmaps[16].pixmap = xpm_load((xpm_map_t) moon17_xpm, XPM_5_6_5, &moon.pixmaps[16].img);
    moon.pixmaps[17].pixmap = xpm_load((xpm_map_t) moon18_xpm, XPM_5_6_5, &moon.pixmaps[17].img);
    moon.pixmaps[18].pixmap = xpm_load((xpm_map_t) moon19_xpm, XPM_5_6_5, &moon.pixmaps[18].img);
    
    explosion.no_pixamps = 7; 
    explosion.cur_pixamp = 0;
    explosion.x = 0;
    explosion.y = 0;
    explosion.pixmaps = (sprite_t*) malloc(explosion.no_pixamps * sizeof(sprite_t));
    explosion.pixmaps[0].pixmap = xpm_load((xpm_map_t) explosion1_xpm, XPM_5_6_5, &explosion.pixmaps[0].img);
    explosion.pixmaps[1].pixmap = xpm_load((xpm_map_t) explosion2_xpm, XPM_5_6_5, &explosion.pixmaps[1].img);
    explosion.pixmaps[2].pixmap = xpm_load((xpm_map_t) explosion3_xpm, XPM_5_6_5, &explosion.pixmaps[2].img);
    explosion.pixmaps[3].pixmap = xpm_load((xpm_map_t) explosion4_xpm, XPM_5_6_5, &explosion.pixmaps[3].img);
    explosion.pixmaps[4].pixmap = xpm_load((xpm_map_t) explosion5_xpm, XPM_5_6_5, &explosion.pixmaps[4].img);
    explosion.pixmaps[5].pixmap = xpm_load((xpm_map_t) explosion6_xpm, XPM_5_6_5, &explosion.pixmaps[5].img);
    explosion.pixmaps[6].pixmap = xpm_load((xpm_map_t) explosion7_xpm, XPM_5_6_5, &explosion.pixmaps[6].img);

    laser.no_pixamps = 3; 
    laser.cur_pixamp = 0;
    laser.x = 0;
    laser.y = 0;
    laser.pixmaps = (sprite_t*) malloc(laser.no_pixamps * sizeof(sprite_t));
    laser.pixmaps[0].pixmap = xpm_load((xpm_map_t) laser1_xpm, XPM_5_6_5, &laser.pixmaps[0].img);
    laser.pixmaps[1].pixmap = xpm_load((xpm_map_t) laser2_xpm, XPM_5_6_5, &laser.pixmaps[1].img);
    laser.pixmaps[2].pixmap = xpm_load((xpm_map_t) laser3_xpm, XPM_5_6_5, &laser.pixmaps[2].img);
    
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
sprite_t get_leaderboard_btn_sprite() { return leaderboard_btn; }
sprite_t get_leaderboard_btn_on_sprite() { return leaderboard_btn_on; }

sprite_t get_home_btn_sprite() { return home_btn; }
sprite_t get_crosshair_sprite() { return crosshair; }
sprite_t get_cannon1_sprite() { return cannon1; }
sprite_t get_cannon2_sprite() { return cannon2; }
animated_sprite_t get_bullet_blue_sprite() { return bullet_blue; }
animated_sprite_t get_bullet_red_sprite() { return bullet_red; }
animated_sprite_t get_asteroid_sprite() { return asteroid; }
animated_sprite_t get_moon_sprite() { return moon; }
animated_sprite_t get_explosion_sprite() { return explosion; }
animated_sprite_t get_laser_sprite() { return laser; }

sprite_t get_continue_btn_sprite() { return continue_btn;}
sprite_t get_continue_btn_on_sprite() { return continue_btn_on; }
sprite_t get_menu_btn_sprite() { return menu_btn;}
sprite_t get_menu_btn_on_sprite() { return menu_btn_on; }
