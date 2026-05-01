// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <lcom/lab5.h>

#include <stdint.h>
#include <stdio.h>

// Any header files included below this line should have been created by you
#include "graphics.h"

static char *video_mem;
static vbe_mode_info_t vmi;
static unsigned bytes_per_pixel;

int main(int argc, char *argv[]) {
    // sets the language of LCF messages (can be either EN-US or PT-PT)
    lcf_set_language("EN-US");

    // enables to log function invocations that are being "wrapped" by LCF
    // [comment this out if you don't want/need it]
    lcf_trace_calls("/home/lcom/labs/lab5/trace.txt");

    // enables to save the output of printf function calls on a file
    // [comment this out if you don't want/need it]
    lcf_log_output("/home/lcom/labs/lab5/output.txt");

    // handles control over to LCF
    // [LCF handles command line arguments and invokes the right function]
    if (lcf_start(argc, argv))
        return 1;

    // LCF clean up tasks
    // [must be the last statement before return]
    lcf_cleanup();

    return 0;
}

int(video_test_init)(uint16_t mode, uint8_t delay) {
    if (set_graphic_mode(mode) != 0) {
        return 1;
    }
    sleep(delay);
    if (vg_exit() != 0) {
        return 1;
    }
    return 0;
}

int(video_test_rectangle)(uint16_t mode, uint16_t x, uint16_t y,
                          uint16_t width, uint16_t height, uint32_t color) {

    struct minix_mem_range mr;
    unsigned int vram_base;
    unsigned int vram_size;

    if (vbe_get_mode_info(mode, &vmi) != 0) return 1;

    
    vram_base = vmi.PhysBasePtr;
    bytes_per_pixel = (vmi.BitsPerPixel + 7) / 8;
    vram_size = vmi.XResolution * vmi.YResolution * bytes_per_pixel;

    mr.mr_base = vram_base;
    mr.mr_limit = mr.mr_base + vram_size;

    if (sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr) != 0)
        return 1;

    // Map VRAM into process address space
    video_mem = vm_map_phys(SELF, (void *)mr.mr_base, vram_size);
    if (video_mem == MAP_FAILED)
        return 1;

    // Set graphics mode using helper function (from graphics.c)
    if (set_graphic_mode(mode) != 0)
        return 1;

    // Draw the rectangle
    for (uint16_t i = 0; i < height; i++) {
        for (uint16_t j = 0; j < width; j++) {

         
            unsigned int pos = ((y + i) * vmi.XResolution + (x + j)) * bytes_per_pixel;

        
            memcpy(&video_mem[pos], &color, bytes_per_pixel);
        }
    }

    // Wait for ESC key (polling)
    uint8_t scancode = 0;
    while (scancode != 0x81) {
        util_sys_inb(0x60, &scancode);
    }

    // Return to text mode
    vg_exit();


    return 0;
}

int(video_test_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
    /* To be completed */
    printf("%s(%8p, %u, %u): under construction\n", __func__, xpm, x, y);

    return 1;
}

