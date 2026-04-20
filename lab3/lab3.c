#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>

#include "i8042.h"
#include "kbc.h"

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(kbd_test_scan)() {
  int ipc_status;
  message msg;
  int r;
  uint8_t bytes[2], size = 0, bit_no;
  bool running = true;

  if (kbd_subscribe_int(&bit_no) != 0)
    return 1;

  while( running ) { /* You may want to use a different condition */
      /* Get a request message. */
      if ( (r = driver_receive(ANY, &msg, &ipc_status)) != 0 ) { 
          printf("driver_receive failed with: %d", r);
          continue;
      }
      if (is_ipc_notify(ipc_status)) { /* received notification */
          switch (_ENDPOINT_P(msg.m_source)) {
              case HARDWARE: /* hardware interrupt notification */
                  if (msg.m_notify.interrupts & IRQ_SET_KBD) { /* subscribed interrupt */
                    kbc_ih();

                    if (!kbd_has_error()) {
                      uint8_t sc = kbd_get_scancode();
                      bytes[size] = sc;
                      size++;

                      if (sc == PREFIX_SPECIAL_KEYS)
                        continue;
              
                      bool make = true;
                      if ((sc & MAKE_BREAK) != 0)
                        make = false;
                      
                      kbd_print_scancode(make, size, bytes);
                      
                      if (sc == ESC_KEY_BREAK)
                        running = false;
                      
                      size = 0;
                    }   
                  }
                  break;
              default:
                  break; /* no other notifications expected: do nothing */
          }
      } else { /* received a standard message, not a notification */
          /* no standard messages expected: do nothing */
      }
  }

  if (kbd_unsubscribe_int() != 0)
    return 1;  

  return 0;
}

int(kbd_test_poll)() {

  uint8_t status, data;
  uint8_t bytes[2];
  uint8_t size = 0;
  bool running = true;

  while (running) {

    if (util_sys_inb(STATUS_REG, &status) != 0) {
      tickdelay(micros_to_ticks(DELAY_US));
      continue;
    }  

    if (status & BIT(0)) { 

      if (util_sys_inb(KBC_OB, &data) != 0) {
        size = 0;
        continue;
      }  

      // verificar erros (parity + timeout)
      if (status & (PARITY_ERR | TIMEOUT_ERR)) {
        size = 0;
        continue;
      }  

      bytes[size] = data;
      size++;

      if (data == PREFIX_SPECIAL_KEYS)
        continue;

      bool make = true;
      if (data & MAKE_BREAK)
        make = false;

      kbd_print_scancode(make, size, bytes);

      if (data == ESC_KEY_BREAK)
        running = false;

      size = 0;
    }

    tickdelay(micros_to_ticks(DELAY_US));
  }

  uint8_t cmd_byte;
    if (kbc_read_command_byte(&cmd_byte) != 0) return 1;
    
    // Ativa o bit 0 (Keyboard Interrupts)
    cmd_byte |= BIT(0); 
    
    if (kbc_write_command_byte(cmd_byte) != 0) return 1;
    
  return 0;
}

int(kbd_test_timed_scan)(uint8_t n) {
  int ipc_status;
  message msg;
  int r;
  int timer_hook_id = 0;
  uint32_t timer_irq_set = BIT(timer_hook_id);
  uint8_t bytes[2];
  uint8_t size = 0, bit_no;
  bool running = true;
  uint32_t ticks = 0;
  uint32_t limit = n * sys_hz();

  if (kbd_subscribe_int(&bit_no) != 0)
    return 1;
    
  if (sys_irqsetpolicy(0, IRQ_REENABLE, &timer_hook_id) != 0) {
    sys_irqrmpolicy(&timer_hook_id);
    return 1;
  }

  while( running ) { 
      if ( (r = driver_receive(ANY, &msg, &ipc_status)) != 0 ) { 
          printf("driver_receive failed with: %d", r);
          continue;
      }
      if (is_ipc_notify(ipc_status)) { 
          switch (_ENDPOINT_P(msg.m_source)) {
              case HARDWARE: 
                  if (msg.m_notify.interrupts & IRQ_SET_KBD) { 
                    kbc_ih();

                    if (!kbd_has_error()) {
                      uint8_t sc = kbd_get_scancode();
                      bytes[size] = sc;
                      size++;
                      
                      bool make = true;
                      if ((sc & MAKE_BREAK) != 0)
                        make = false;
                      
                      if (sc == PREFIX_SPECIAL_KEYS) {
                        ticks = 0;
                        continue;
                      }
                      
                      kbd_print_scancode(make, size, bytes);
                      
                      if (sc == ESC_KEY_BREAK)
                        running = false;
                      
                      size = 0;
                      ticks = 0;
                    }   
                  }
                  if (msg.m_notify.interrupts & timer_irq_set) { 
                      timer_int_handler();

                      ticks++;
                      if (ticks >= limit) {
                          running = false;
                      }
                  }
                  break;
              default:
                  break; 
          }
      } 
  }

  if (kbd_unsubscribe_int(&bit_no) != 0) 
    return 1; 
  if (sys_irqrmpolicy(&timer_hook_id) != 0)
    return 1;

  return 0;
}
