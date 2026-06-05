#ifndef _LCOM_MOUSE_H_
#define _LCOM_MOUSE_H_

#include <lcom/lcf.h>
#include "i8042.h"
#include "kbc.h"
#include "timer.h"

#include "utils.h"

typedef struct {
    uint8_t scancode; //= 0;
    int hook_id; //= 2;
    uint8_t packet_bytes[3];
    uint8_t byte_index; //= 0;
    uint32_t irq_set;
    uint8_t bit_no;  
    struct packet p;
} MouseData;

MouseData* (get_mouse_data)();

int (handle_mouse_int_cb)(callback_t f, UserData data, uint32_t *irq_set, uint32_t *timer_set);

void (mouse_ih)();
bool (mouse_packet_ready)();
void (mouse_get_packet)(struct packet *p);
int (mouse_subscribe_int)(uint8_t *bit_no);
int (mouse_unsubscribe_int)();
void (mouse_parse_packet)(uint8_t *packet, struct packet *p);
int (mouse_write_command)(uint8_t cmd);
int (mouse_disable_data_reporting)();
uint8_t (mouse_get_scancode)();
bool (mouse_has_error)();
int (print_packet_int)(uint32_t *irq_set, void (*func)(),  uint32_t *mouse_set);
int (handle_mouse_int)(uint32_t *irq_set, void (*func)(), uint32_t *mouse_set);

#endif /* _LCOM_MOUSE_H */
