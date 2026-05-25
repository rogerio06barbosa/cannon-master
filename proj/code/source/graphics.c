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

int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color) {
    if (x >= gd.vmi.XResolution || y >= gd.vmi.YResolution) 
        return 0;

    unsigned int pixel_pos = (x + y * gd.vmi.XResolution) * gd.bytes_per_pixel;
    uint8_t *dest = (uint8_t *)gd.video_mem + pixel_pos;
    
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

int (release_esc_key)() {
    KeyboardData* kbd_data = get_kbd_data();
    IntData* int_data = get_int_data();

    if (kbd_subscribe_int(&kbd_data->bit_no) != 0)
        return 1;

    kbd_data->running = true;

    while( kbd_data->running ) { /* You may want to use a different condition */
        /* Get a request message. */
        switch (int_data->r = get_irq_set(&int_data->irq_set)) {
        case 0xFF: {
            // READY
            handle_kbd_int(&int_data->irq_set, &kbd_data->irq_set);
        } break;

        case 0: {
            // NOT READY
            // do nothing
        } break;

        default: {
            // ERROR
            printf("driver_receive failed with: %d", int_data->r);
        }
        }
    }  

    if (kbd_unsubscribe_int() != 0) return 1;  

    return 0;
}

int (draw_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
    gd.pixmap = xpm_load(xpm, XPM_INDEXED, &gd.img);

    for (uint16_t i = 0; i < gd.img.width; i++) {
        for (uint16_t j = 0; j < gd.img.height; j++) {
            uint32_t color = *(gd.pixmap + j * gd.img.width + i);
            
            if (vg_draw_pixel(x + i, y + j, color))
                return 1;
        }
    }

    return 0;
}
