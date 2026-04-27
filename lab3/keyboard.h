#ifndef _LCOM_KEYBOARD_H_
#define _LCOM_KEYBOARD_H_

#include <lcom/lcf.h>

#include "i8042.h"

int (kbd_subscribe_int)(uint8_t *bit_no);
int (kbd_unsubscribe_int)();
uint8_t kbd_get_scancode();
bool kbd_has_error();

#endif /* _LCOM_KEYBOARD_H */
