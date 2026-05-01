#ifndef _LCOM_GRAPHICS_H_
#define _LCOM_GRAPHICS_H_

#include <lcom/lcf.h>
#include "../lab3/i8042.h"

typedef struct {
    uint16_t mode;
} GraphicsData;

GraphicsData* (get_graphics_data)();

int (set_graphic_mode)(uint16_t submode);

#endif /* _LCOM_GRAPHICS_H_ */
