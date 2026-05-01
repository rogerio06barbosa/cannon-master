#include "graphics.h"

static GraphicsData graphics_data;

GraphicsData* (get_graphics_data)() {
    return &graphics_data;
}

int (set_graphic_mode)(uint16_t submode) {
    reg86_t reg;
    memset(&reg, 0, sizeof(reg));
    reg.intno = 0x10;
    reg.ah = 0x4F;
    reg.al = 0x02;
    reg.bx = submode | BIT(14);
    if (sys_int86(&reg) != OK) {
        printf("sys_int86() failed \n");
        return 1;
    }
    return 0;
}
