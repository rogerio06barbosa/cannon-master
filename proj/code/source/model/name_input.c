#include "model/name_input.h"
#include "model/font.h"
#include "graphics.h"
#include "assets/assets.h"
#include "i8042.h"

#include <string.h>
#include <stdio.h>

static const char scancode_to_char[] = {
    /* 0x00 */ 0,   0,   '1', '2', '3', '4', '5', '6',
    /* 0x08 */ '7', '8', '9', '0', '-', '=',  0,   0,
    /* 0x10 */ 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I',
    /* 0x18 */ 'O', 'P', '[', ']',  0,   0,  'A', 'S',
    /* 0x20 */ 'D', 'F', 'G', 'H', 'J', 'K', 'L', ';',
    /* 0x28 */ '\'','`',  0,  '\\','Z', 'X', 'C', 'V',
    /* 0x30 */ 'B', 'N', 'M', ',', '.', '/',  0,   0,
};
#define SCANCODE_TABLE_SIZE ((int)(sizeof(scancode_to_char) / sizeof(scancode_to_char[0])))

static char name_buf[MAX_NAME_LEN + 1];
static int  name_len;

void name_input_reset() {
    memset(name_buf, 0, sizeof(name_buf));
    name_len = 0;
}

int name_input_handle_key(uint8_t scancode) {
    /* Ignora break codes */
    if (scancode & 0x80) return 0;

    /* Enter confirma */
    if (scancode == ENTER_KEY_MAKE && name_len > 0)
        return 1;

    /* Backspace apaga */
    if (scancode == 0x0E) {
        if (name_len > 0) {
            name_len--;
            name_buf[name_len] = '\0';
        }
        return 0;
    }

    /* Letra/número */
    if (scancode < SCANCODE_TABLE_SIZE && name_len < MAX_NAME_LEN) {
        char c = scancode_to_char[scancode];
        if (c != 0) {
            name_buf[name_len++] = c;
            name_buf[name_len]   = '\0';
        }
    }

    return 0;
}

const char* name_input_get() {
    return name_buf;
}

void draw_name_input(int score) {
    memcpy(get_graphics_data()->double_buffer,
           get_bg_menu_sprite().pixmap,
           get_graphics_data()->vram_size);

    char line[64];

    draw_centered_string("GAME OVER", 150, 0xF800); /* vermelho */

    sprintf(line, "YOUR SCORE: %d", score);
    draw_centered_string(line, 280, 0xFFFF);

    draw_centered_string("ENTER YOUR NAME:", 400, 0xD6BA);

    /* Caixa de texto com cursor piscante */
    char display[MAX_NAME_LEN + 3];
    sprintf(display, "[ %s_ ]", name_buf);
    draw_centered_string(display, 480, 0x07FF);

    draw_centered_string("BACKSPACE to delete", 600, 0x07FF);
    draw_centered_string("ENTER to confirm",    660, 0x07FF);
}
