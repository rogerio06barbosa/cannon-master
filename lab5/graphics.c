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

    if (gd.mode == VBE_MODE_1) {
        gd.vram_base = gd.vmi.PhysBasePtr;
        gd.bytes_per_pixel = (gd.vmi.BitsPerPixel + 7) / 8;
        gd.vram_size = gd.vmi.XResolution * gd.vmi.YResolution * gd.bytes_per_pixel;
    }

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

    return 0;
}

xpm_row_t const* (get_pic)() {
    static xpm_row_t const pic[] = {
    "32 13 4",      /* number of columns and rows, in pixels, and colors */
    ". 0",          /* ’.’ denotes color value 0 */
    "x 2",          /* ’x’ denotes color value 2 */
    "o 14",         /* .. and so on */
    "+ 4",
    "................................", /* pixels */
    "..............xxx...............",
    "............xxxxxxx.............",
    ".........xxxxxx+xxxxxx..........",
    "......xxxxxxx+++++xxxxxxx.......",
    "....xxxxxxx+++++++++xxxxxxx.....",
    "....xxxxxxx+++++++++xxxxxxx.....",
    "......xxxxxxx+++++xxxxxxx.......",
    ".........xxxxxx+xxxxxx..........",
    "..........ooxxxxxxxoo...........",
    ".......ooo...........ooo........",
    ".....ooo...............ooo......",
    "...ooo...................ooo...."
    };

    return pic;
} 

int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
    for (uint16_t i = x; i < x + len; i++) {
        unsigned int pixel_pos = (i + y * gd.vmi.XResolution) * gd.bytes_per_pixel;
        
        if (memcpy(&gd.video_mem[pixel_pos], &color, gd.bytes_per_pixel))
            return 1;
    }

    return 0;
}

int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {
    unsigned int pixel_pos = (x + y * gd.vmi.XResolution) * gd.bytes_per_pixel;

    if (memcpy(&gd.video_mem[pixel_pos], &color, gd.bytes_per_pixel))
        return 1;

    return 0;
}

void (release_esc_key)() {
    // Wait for ESC key (polling)
    uint8_t scancode = 0;
    while (scancode != ESC_KEY_BREAK) {
        util_sys_inb(KBC_OB, &scancode);
    }
}

int (draw_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
    gd.pixmap = xpm_load(xpm, XPM_INDEXED, &gd.img);

    if (access_vram())
        return 1;

    for (uint16_t i = x; i < x + gd.img.width; i++) {
        for (uint16_t j = y; j < y + gd.img.height; j++) {
            uint8_t *pixel = gd.img.bytes + (j * gd.img.width + i) * gd.bytes_per_pixel;
            uint32_t color = 0;
            if (memcpy(&color, &pixel, gd.bytes_per_pixel))
                return 1;

            if (vg_draw_pixel(i, j, color))
                return 1;       
        }
    }
    
    return 0;
}
