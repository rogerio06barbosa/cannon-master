#include "keyboard.h"
#include "kbc.h"
#include "../lab2/int.h"

static KeyboardData kd;

KeyboardData* (get_kbd_data)() {
    return &kd;
}

// 1.Read the status register and check if there was some communications error
// 2.Read and store a single scancode byte from the KBC Output Buffer
void (kbc_ih)() {
    KbcData* kbc_data = get_kbc_data();

    kbc_data->error = false;

    uint8_t status_byte;
    uint8_t local_sc;  

    if (util_sys_inb(STATUS_REG, &status_byte) != 0) { 
      kbc_data->error = true;
      return;
    }

    if (status_byte & OBF) {  
      if (util_sys_inb(KBC_OB, &local_sc) != 0) {
          kbc_data->error = true;
          return;
      }

      if ((status_byte & (PARITY_ERR | TIMEOUT_ERR)) != 0) {
          kbc_data->error = true;
          return;
      }
      
      kd.scancode = local_sc;
    }        
    else 
      kbc_data->error = true;
} 

int (kbd_subscribe_int)(uint8_t *bit_no) {
  if (bit_no == NULL) return 1;

  kd.hook_id = 1;

  *bit_no = (uint8_t) kd.hook_id;

  if(sys_irqsetpolicy(IRQ_KBD, IRQ_REENABLE | IRQ_EXCLUSIVE, &kd.hook_id) != 0)
    return 1;

  return 0;
}

int (kbd_unsubscribe_int)() {
  if(sys_irqrmpolicy(&kd.hook_id) != 0)
    return 1;

  return 0;
}

bool (kbd_process_byte)(uint8_t data) {
    kd.bytes[kd.size++] = data;

    if (data == PREFIX_SPECIAL_KEYS)
        return false;

    return true; 
}

bool (kbd_process_scancode)() {
    uint8_t sc = kd.scancode;
    if (kd.size >= 2) kd.size = 0; 
    kd.bytes[kd.size++] = sc;

    if (sc == PREFIX_SPECIAL_KEYS) return false; 

    kd.make = !(sc & BIT(7)); 
    
    return true;
}

void (kbd_get_bytes)(uint8_t *bytes, uint8_t *size, bool *make) {
    kd.size = *size;

    for (int i = 0; i < kd.size; i++) 
        kd.bytes[i] = bytes[i];

    *make = !(kd.bytes[kd.size - 1] & MAKE_BREAK);
    kd.size = 0;
}

bool (kbd_is_esc)() {
    return kd.bytes[kd.size - 1] == ESC_KEY_BREAK;
}

void (kbd_reset_buffer)() { 
    kd.size = 0; 
}

bool (kbd_has_error)() {
    KbcData* kbc_data = get_kbc_data();

    return kbc_data->error;
}

int (handle_kbd_with_data)(uint32_t *irq_set, void *data, void (*func)(void *),  uint32_t *kbd_set) {
    if (*irq_set & *kbd_set) {
        kbc_ih();

        if (func != NULL) func(data);
    }

    return 0;
}

void (print_scancode_int)() {
   kbc_ih();

    if (kbd_has_error()) return;   

    if (kbd_process_scancode()) {
        kbd_print_scancode(kd.make, kd.size, kd.bytes);

        if (kbd_is_esc()) {
            kd.running = false;
            return;
        }    

        kd.size = 0;
    }
}

int (handle_kbd_int)(uint32_t *irq_set, uint32_t *kbd_set) {
    if (*irq_set & *kbd_set) {
        kbc_ih();
        
        if (kbd_has_error()) return 1;   

        if (kbd_process_scancode()) {
            kd.size = 0;
        }
    }

    return 0;
}

void (handle_kbd_poll)() {
    KbcData* kbc_data = get_kbc_data();

    if (kbc_read(KBC_OB, &kbc_data->data, false) == 0) {
        if (kbd_process_byte(kbc_data->data)) {
            kd.make = !(kbc_data->data & MAKE_BREAK);

            kbd_print_scancode(kd.make, kd.size, kd.bytes);

            if (kbd_is_esc()) kd.running = false;

            kd.size = 0;
        }
    
        tickdelay(micros_to_ticks(DELAY_US));
    }
}

int(release_esc_key)() {
  IntData* int_data = get_int_data();

  if (kbd_subscribe_int(&kd.bit_no) != 0)
    return 1;

  kd.running = true;

  while( kd.running ) { /* You may want to use a different condition */
      /* Get a request message. */
    switch (int_data->r = get_irq_set(&int_data->irq_set)) {
      case 0xFF: {
          // READY
          handle_kbd_int(&int_data->irq_set, &kd.irq_set);
          
          if (int_data->irq_set & kd.irq_set) {
            if (kbd_is_esc()) {
                kd.running = false;
            }
          }  
          
      } break;

      case 0: {
          // NOT READY
          // do nothing
      } break;

      default: {
          // ERROR
          printf("driver_receive failed with: %d", int_data->r);
      }
    }
  }  

  if (kbd_unsubscribe_int() != 0) return 1;  

  return 0;
}

int (handle_kbd_int_cb)(callback_t f, UserData data, uint32_t *irq_set, uint32_t *kbd_set) {
    if (!(*irq_set & *kbd_set))
        return 0; 

    kbc_ih();
    if (kbd_has_error()) return 1;

    if (kbd_process_scancode()) {
        if (f != NULL) {
            if (f((DriverData) &kd, data) != 0)
                return 1;
        }
        kd.size = 0;  
    }

    return 0;
}
