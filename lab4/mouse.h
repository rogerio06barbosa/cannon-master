#ifndef _LCOM_MOUSE_H_
#define _LCOM_MOUSE_H_

#include <lcom/lcf.h>

void (mouse_ih)();
bool (mouse_packet_ready)();
void (mouse_get_packet)(struct packet *p);
int (mouse_subscribe_int)(uint8_t *bit_no);
int (mouse_unsubscribe_int)();
void (mouse_parse_packet)(uint8_t *packet, struct packet *p);
int (mouse_write_command)(uint8_t cmd);
int (mouse_disable_data_reporting)();

int handle_mouse_with_data(uint32_t *irq_set, void *data, void (*func)(void*), uint32_t *mouse_set);


uint8_t mouse_get_scancode();
bool mouse_has_error();

#endif /* _LCOM_MOUSE_H */
