#include "model/leaderboard.h"
#include "model/font.h"
#include "graphics.h"
#include "assets/assets.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Leaderboard lb;

Leaderboard* get_leaderboard() {
    return &lb;
}

void leaderboard_load() {
    lb.count = 0;

    FILE *f = fopen(SCORES_FILE, "r");
    if (f == NULL) return; 

    while (lb.count < MAX_LEADERBOARD_ENTRIES) {
        LeaderboardEntry *e = &lb.entries[lb.count];
        if (fscanf(f, "%16s %d", e->name, &e->score) != 2)
            break;
        lb.count++;
    }

    fclose(f);
}

void leaderboard_insert(const char *name, int score) {
    int pos = lb.count;
    for (int i = 0; i < lb.count; i++) {
        if (score > lb.entries[i].score) {
            pos = i;
            break;
        }
    }

    /* Não entra no top se a lista estiver cheia e o score for pior */
    if (pos >= MAX_LEADERBOARD_ENTRIES) return;

    /* Desloca entradas para baixo */
    int last = lb.count < MAX_LEADERBOARD_ENTRIES ? lb.count : MAX_LEADERBOARD_ENTRIES - 1;
    for (int i = last; i > pos; i--) {
        lb.entries[i] = lb.entries[i - 1];
    }

    strncpy(lb.entries[pos].name, name, MAX_NAME_LEN);
    lb.entries[pos].name[MAX_NAME_LEN] = '\0';
    lb.entries[pos].score = score;

    if (lb.count < MAX_LEADERBOARD_ENTRIES)
        lb.count++;
}

void leaderboard_save() {
    FILE *f = fopen(SCORES_FILE, "w");
    if (f == NULL) return;

    for (int i = 0; i < lb.count; i++) {
        fprintf(f, "%s %d\n", lb.entries[i].name, lb.entries[i].score);
    }

    fclose(f);
}

void draw_leaderboard() {
    memcpy(get_graphics_data()->double_buffer,
           get_bg_menu_sprite().pixmap,
           get_graphics_data()->vram_size);

    draw_centered_string("LEADERBOARD", 100, 0xFFFF);

    if (lb.count == 0) {
        draw_centered_string("No scores yet!", 400, 0xB5B6);
    } else {
        sprite_t font = get_font_sprite();
        int char_width = font.img.width / 16;
        int char_height = font.img.height / 84;
        int line_height = char_height + 10;

        for (int i = 0; i < lb.count; i++) {
            char rank[8], score[16];
            sprintf(rank,  "%d.", i + 1);
            sprintf(score, "%d",  lb.entries[i].score);

            uint16_t color = (i == 0) ? 0xFEA0 : 0xB5B6;
            uint16_t y = 220 + i * line_height;

            for (int j = 0; rank[j] != '\0'; j++)
                draw_char_color(font, rank[j], 350 + j * char_width, y, color);

            for (int j = 0; lb.entries[i].name[j] != '\0'; j++)
                draw_char_color(font, lb.entries[i].name[j], 450 + j * char_width, y, color);

            draw_char_color(font, '-', 750, y, color);

            for (int j = 0; score[j] != '\0'; j++)
                draw_char_color(font, score[j], 820 + j * char_width, y, color);
        }
    }

    draw_centered_string("Press ENTER", 680, 0x07FF);
    draw_centered_string("to return to menu", 750, 0x07FF);
}
