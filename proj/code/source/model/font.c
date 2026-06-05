#include "model/font.h"
#include "assets/assets.h"

int draw_char(sprite_t font_sprite, char c, uint16_t x, uint16_t y) {
    int index = c - 32; 

    int col = 16;
    int char_width = font_sprite.img.width / col;  
    int rows = 84;
    int char_height = font_sprite.img.height / rows;

    int sprite_x = (index % col) * char_width;
    int sprite_y = (index / col) * char_height;

    uint16_t *pixels = (uint16_t *) font_sprite.pixmap;

    for (int j = 0; j < char_height; j++) {
        int row_offset = (sprite_y + j) * font_sprite.img.width; 
    
        for (int i = 0; i < char_width; i++) {
            uint16_t color = *(pixels + row_offset + (sprite_x + i));
            
            if (color == 0xFFFF) {
                vg_draw_pixel(x + i, y + j, color);
            }
        }
    }
    
    return 0;
}

int draw_char_color(sprite_t font_sprite, char c, uint16_t x, uint16_t y, uint16_t draw_color) {
    int index = c - 32; 

    int col = 16;
    int char_width = font_sprite.img.width / col;  
    int rows = 84;
    int char_height = font_sprite.img.height / rows;

    int sprite_x = (index % col) * char_width;
    int sprite_y = (index / col) * char_height;

    uint16_t *pixels = (uint16_t *) font_sprite.pixmap;

    for (int j = 0; j < char_height; j++) {
        int row_offset = (sprite_y + j) * font_sprite.img.width; 
    
        for (int i = 0; i < char_width; i++) {
            uint16_t color = *(pixels + row_offset + (sprite_x + i));
            
            if (color == 0xFFFF) {
                vg_draw_pixel(x + i, y + j, draw_color);
            }
        }
    }
    
    return 0;
}

int draw_string(sprite_t font_sprite, const char* text, uint16_t start_x, uint16_t start_y) {
    int x_curr = start_x;
    int col = 16;
    int char_width = font_sprite.img.width / col;

    for (int i = 0; text[i] != '\0'; i++) {
        draw_char(font_sprite, text[i], x_curr, start_y);
        x_curr += char_width; 
    }
    
    return 0;
}

void draw_centered_string(const char* text, uint16_t y, uint16_t color) {
    sprite_t font_sprite = get_font_sprite();
    int col = 16;
    int char_width = font_sprite.img.width / col;
    int len = strlen(text);
    int text_w = len * char_width;
    int start_x = 640 - (text_w / 2);
    
    int x_curr = start_x;
    for (int i = 0; text[i] != '\0'; i++) {
        draw_char_color(font_sprite, text[i], x_curr, y, color);
        x_curr += char_width;
    }
}
