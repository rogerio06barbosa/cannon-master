#ifndef _LCOM_MOUSE_H_
#define _LCOM_MOUSE_H_

#include <lcom/lcf.h>

void (mouse_ih)();
int (mouse_subscribe_int)(uint8_t *bit_no);
int (mouse_unsubscribe_int)();
void (mouse_parse_packet)(uint8_t *packet, struct packet *p);
uint8_t mouse_get_scancode();
bool mouse_has_error();
int mouse_disable_data_reporting();

#endif /* _LCOM_KBC_H */
