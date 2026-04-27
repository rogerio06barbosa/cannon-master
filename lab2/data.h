#ifndef _LCOM_DATA_H_
#define _LCOM_DATA_H_

#include <lcom/lcf.h>
#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t counter = 0;
} CounterData;

typedef struct {
    int timer_hook_id = 0;
} TimerData;

typedef struct {
    uint8_t scancode = 0;
    bool error = false;
    int kbd_hook_id = 1;
} KeyboardData;

typedef struct {
    uint8_t scancode = 0;
    bool error = false;
    int mouse_hook_id = 2;
    uint8_t packet_bytes[3];
    uint8_t byte_index = 0;
} MouseData;

/*
typedef struct {
    (...)
} GraphicsData;
*/

#endif /* _LCOM_DATA_H */
