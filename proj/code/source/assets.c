#include "assets/assets.h"
#include "assets/background.xpm" 

static sprite_t bg;

void load_all_assets() {
    bg.pixmap = xpm_load((xpm_map_t) background_xpm, XPM_5_6_5, &bg.img);
}

sprite_t get_bg_sprite() { return bg; }

/*
uint8_t* get_bg_pixmap() { return bg_pixmap; }
xpm_image_t get_bg_img() { return bg_img; }


uint8_t* get_bg_pixmap() { return bg_pixmap; }
xpm_image_t get_bg_img() { return bg_img; }


uint8_t* get_bg_pixmap() { return bg_pixmap; }
xpm_image_t get_bg_img() { return bg_img; }


uint8_t* get_bg_pixmap() { return bg_pixmap; }
xpm_image_t get_bg_img() { return bg_img; }
*/
