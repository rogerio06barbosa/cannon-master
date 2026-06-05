#ifndef _LCOM_FONT_H_
#define _LCOM_FONT_H_

#include <lcom/lcf.h>
#include <string.h>

#include "graphics.h"

int draw_char(sprite_t font_sprite, char c, uint16_t x, uint16_t y);
int draw_char_color(sprite_t font_sprite, char c, uint16_t x, uint16_t y, uint16_t draw_color);
int draw_string(sprite_t font_sprite, const char* text, uint16_t start_x, uint16_t start_y);
void draw_centered_string(const char* text, uint16_t y, uint16_t color);

#endif /* _LCOM_FONT_H */
