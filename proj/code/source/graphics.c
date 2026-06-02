#include "graphics.h"

static GraphicsData gd;

GraphicsData* (get_graphics_data)() {
    return &gd;
}

int (set_graphics_mode)(uint16_t mode) {
    reg86_t reg;
    memset(&reg, 0, sizeof(reg));
    reg.intno = VIDEO_CARD;
    reg.ah = AH_SET_VBE_MODE;
    reg.al = AL_SET_VBE_MODE;
    reg.bx = mode | BIT(14);
    if (sys_int86(&reg) != OK) {
        printf("sys_int86() failed \n");
        return 1;
    }
    return 0;
}

int (access_vram)() {
    if (vbe_get_mode_info(gd.mode, &gd.vmi))
        return 1;

    gd.vram_base = gd.vmi.PhysBasePtr;
    gd.bytes_per_pixel = (gd.vmi.BitsPerPixel + 7) / 8;
    gd.vram_size = gd.vmi.XResolution * gd.vmi.YResolution * gd.bytes_per_pixel;

    /* Grant memory mapping permissions */
    gd.mr.mr_base = (phys_bytes) gd.vram_base;
    gd.mr.mr_limit = gd.mr.mr_base + gd.vram_size;  

    if (OK != (gd.r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &gd.mr)))
        panic("sys_privctl (ADD_MEM) failed: %d\n", gd.r);

    /* Map memory */
    gd.video_mem = vm_map_phys(SELF, (void *)gd.mr.mr_base, gd.vram_size);

    if(gd.video_mem == MAP_FAILED) {
        panic("couldn't map video memory");
        return 1;
    }    

    gd.double_buffer = (uint8_t *) malloc(gd.vram_size);
    if (gd.double_buffer == NULL) {
        panic("couldn't allocate memory for double buffer");
        return 1;
    } 

    return 0;
}

int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {
    if (x >= gd.vmi.XResolution || y >= gd.vmi.YResolution) 
        return 0;

    unsigned int pixel_pos = (x + y * gd.vmi.XResolution) * gd.bytes_per_pixel;
    uint8_t *dest = (uint8_t *)gd.double_buffer + pixel_pos;
    
    memcpy(dest, &color, gd.bytes_per_pixel);
    return 0;
}

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
    for (uint16_t i = 0; i < len; i++) {
        if (x + i < gd.vmi.XResolution && y < gd.vmi.YResolution)
            if (vg_draw_pixel(x + i, y, color) != 0) 
                return 1;
    }    

    return 0;
}

int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
    for (uint16_t j = y; j < y + height; j++)
        vg_draw_hline(x, j, width, color);

    return 0;
}

int (draw_xpm)(sprite_t sprite, uint16_t x, uint16_t y) {
    if (gd.mode == VBE_MODE_1) {
        for (uint16_t i = 0; i < sprite.img.width; i++) {
            for (uint16_t j = 0; j < sprite.img.height; j++) {
                uint32_t color = *(sprite.pixmap + j * sprite.img.width + i);
                vg_draw_pixel(x + i, y + j, color);
            }
        }
    }
    else if (gd.mode == VBE_MODE_4) {
        uint16_t *pixel_array = (uint16_t *) sprite.pixmap;
        uint16_t transparent_color = xpm_transparency_color(XPM_5_6_5);

        for (uint16_t i = 0; i < sprite.img.width; i++) {
            for (uint16_t j = 0; j < sprite.img.height; j++) {
                uint16_t color = *(pixel_array + j * sprite.img.width + i);
                
                if (color != transparent_color) {
                    vg_draw_pixel(x + i, y + j, color);
                }
            }
        }
    }

    return 0;
}

int (draw_xpm_scaled)(sprite_t sprite, uint16_t x, uint16_t y, uint8_t scale) {
    if (gd.mode == VBE_MODE_1) {
        for (uint16_t i = 0; i < sprite.img.width; i++) {
            for (uint16_t j = 0; j < sprite.img.height; j++) {
                uint32_t color = *(sprite.pixmap + j * sprite.img.width + i);
                vg_draw_rectangle(x + (i * scale), y + (j * scale), scale, scale, color);
            }
        }
    }
    else if (gd.mode == VBE_MODE_4) {
        uint16_t *pixel_array = (uint16_t *) sprite.pixmap;
        uint16_t transparent_color = xpm_transparency_color(XPM_5_6_5);

        for (uint16_t i = 0; i < sprite.img.width; i++) {
            for (uint16_t j = 0; j < sprite.img.height; j++) {
                uint16_t color = *(pixel_array + j * sprite.img.width + i);
                
                if (color != transparent_color) {
                    vg_draw_rectangle(x + (i * scale), y + (j * scale), scale, scale, color);
                }
            }
        }
    }

    return 0;
}

int (copy_buffer_to_vram)() {
    memcpy(gd.video_mem, gd.double_buffer, gd.vram_size);
    return 0;
}

int (clear_double_buffer)() {
    memset(gd.double_buffer, 0, gd.vram_size);
    return 0;
}
