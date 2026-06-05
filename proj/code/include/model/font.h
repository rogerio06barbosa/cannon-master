/**
 * @file font.h
 * @brief Font rendering functions.
 */

#ifndef _LCOM_FONT_H_
#define _LCOM_FONT_H_

#include <lcom/lcf.h>
#include <string.h>

#include "graphics.h"

/**
 * @brief Draws a single character using the default color.
 * @param font_sprite The sprite sheet containing the font.
 * @param c The character to draw.
 * @param x X coordinate.
 * @param y Y coordinate.
 * @return 0 on success.
 */
int draw_char(sprite_t font_sprite, char c, uint16_t x, uint16_t y);

/**
 * @brief Draws a single character with a specific color.
 * @param font_sprite The sprite sheet containing the font.
 * @param c The character to draw.
 * @param x X coordinate.
 * @param y Y coordinate.
 * @param draw_color The color in RGB 5:6:5 format.
 * @return 0 on success.
 */
int draw_char_color(sprite_t font_sprite, char c, uint16_t x, uint16_t y, uint16_t draw_color);

/**
 * @brief Draws a full string on the screen.
 * @param font_sprite The sprite sheet containing the font.
 * @param text The string to draw.
 * @param start_x Starting X coordinate.
 * @param start_y Starting Y coordinate.
 * @return 0 on success.
 */
int draw_string(sprite_t font_sprite, const char* text, uint16_t start_x, uint16_t start_y);

/**
 * @brief Draws a string horizontally centered on the screen.
 * @param text The string to draw.
 * @param y The Y coordinate.
 * @param color The color to draw the text in.
 */
void draw_centered_string(const char* text, uint16_t y, uint16_t color);

#endif /* _LCOM_FONT_H_ */
