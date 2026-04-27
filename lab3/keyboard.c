#include "keyboard.h"

int (kbd_subscribe_int)(uint8_t *bit_no) {
  if (bit_no == NULL) return 1;

  *bit_no = (uint8_t) kbd_hook_id;

  if(sys_irqsetpolicy(IRQ_KBD, IRQ_REENABLE | IRQ_EXCLUSIVE, &kbd_hook_id) != 0)
    return 1;

  return 0;
}

int (kbd_unsubscribe_int)() {
  if(sys_irqrmpolicy(&kbd_hook_id) != 0)
    return 1;

  return 0;
}

uint8_t kbd_get_scancode() {
    return scancode;
}

bool kbd_has_error() {
    return error;
}