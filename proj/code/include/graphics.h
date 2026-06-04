#ifndef _LCOM_GRAPHICS_H_
#define _LCOM_GRAPHICS_H_

#include <lcom/lcf.h>
#include <string.h>
#include <math.h>

#include "i8042.h"
#include "keyboard.h"
#include "int.h"

#include "utils.h"

// BIOS Standard Services
#define VIDEO_CARD 0x10
#define PC_CONFIG 0x11
#define MEM_CONFIG 0x12
#define KBD_CONFIG 0x16

// VBE Functions
// 1. Set VBE Mode
#define AH_SET_VBE_MODE 0x4F
#define AL_SET_VBE_MODE 0x02
// 2. Return VBE Mode Info
#define AH_VBE_MODE_INFO 0x4F
#define AL_VBE_MODE_INFO 0x01
// 3. Return VBE Controller Info
#define AH_VBE_CONT_INFO 0x4F
#define AL_VBE_CONT_INFO 0x01

// BIOS Set Video Mode
#define AH_VIDEO_MODE 0x00
// Text Mode (Minix default)
#define AL_TEXT_MODE 0x03

// VBE Modes
#define VBE_MODE_1 0x105    // 1024x768     Indexed         8
#define VBE_MODE_2 0x110	// 640x480      Direct color    15 (1:5:5:5)
#define VBE_MODE_3 0x115	// 800x600	    Direct color	24 (8:8:8)
#define VBE_MODE_4 0x11A	// 1280x1024    Direct color    16 (5:6:5)
#define VBE_MODE_5 0x14C	// 1152x864	    Direct color	32 (8:8:8:8)

typedef struct {
    uint8_t* pixmap;
    xpm_image_t img;
} sprite_t;

typedef struct {
    uint8_t no_pixamps;
    uint8_t cur_pixamp;
    sprite_t pixmaps[8];
    uint16_t x;
    uint16_t y;
} animated_sprite_t;

typedef struct {
    reg86_t reg;
    uint16_t mode;

    char *video_mem;          /* Virtual address to which VRAM is mapped */
    vbe_mode_info_t vmi;      /* VBE mode info */
    unsigned bytes_per_pixel; /* Number of VRAM bytes per pixel */

    int r;
    struct minix_mem_range mr;
    unsigned int vram_base;          /* VRAM's physical addresss */
    unsigned int vram_size;

    uint16_t width;
    uint16_t height;

    uint8_t *double_buffer;
} GraphicsData;

GraphicsData* (get_graphics_data)();

/* 
To be implemented:
1. Use vbe_get_mode_info() to initialize vmi
2. Set vram_base and vram_size according to VBE mode information
3. Set other relevant static global variables
*/
int (set_graphics_mode)(uint16_t mode);
int (access_vram)();
int (vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);
int (vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color);
int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);
int (draw_xpm)(sprite_t sprite, uint16_t x, uint16_t y);
int (draw_xpm_rotated)(sprite_t sprite, uint16_t center_x, uint16_t center_y, double angle);
// int vbe_get_mode_info(uint16_t mode, vbe_mode_info_t *vmi_p);
// int sys_privctl(endpoint_t proc_ep, int request, void *p);
// void *vm_map_phys(endpoint_t who, void *phaddr, size_t len);
// uint8_t *xpm_load(xpm_map_t xmap, enum xpm_image_type type, xpm_image_t *img);

int (copy_buffer_to_vram)();
int (clear_double_buffer)();

#endif /* _LCOM_GRAPHICS_H */
