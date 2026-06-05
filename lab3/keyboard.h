#ifndef _LCOM_KEYBOARD_H_
#define _LCOM_KEYBOARD_H_

#include <lcom/lcf.h>

#include "i8042.h"

#include "utils.h"


typedef struct {
    uint8_t scancode; //= 0;
    int hook_id; //= 1;
    uint8_t bytes[2];
    uint8_t size; //= 0;
    uint8_t bit_no;  
    uint32_t irq_set;
    bool running;
    bool make;
} KeyboardData;

KeyboardData* (get_kbd_data)();

int (handle_kbd_int_cb)(callback_t f, UserData data, uint32_t *irq_set, uint32_t *timer_set);

void (kbc_ih)();
int (kbd_subscribe_int)(uint8_t *bit_no);
int (kbd_unsubscribe_int)();
bool (kbd_process_byte)(uint8_t data);
bool (kbd_process_scancode)();
void (kbd_get_bytes)(uint8_t *bytes, uint8_t *size, bool *make);
bool (kbd_is_esc)();
int(release_esc_key)();
void (kbd_reset_buffer)();
uint8_t (kbd_get_sc)();
bool (kbd_has_error)();
int (handle_kbd_with_data)(uint32_t *irq_set, void *data, void (*func)(void*), uint32_t *kbd_set);
void (print_scancode_int)();
int (handle_kbd_int)(uint32_t *irq_set, uint32_t *kbd_set);
void (handle_kbd_poll)();

#endif /* _LCOM_KEYBOARD_H */
