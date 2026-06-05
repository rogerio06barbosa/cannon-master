#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include <stdbool.h>
#include <stdint.h>

#include "kbc.h"
#include "keyboard.h"
#include "../lab2/timer.h"
#include "../lab2/int.h"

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
  KeyboardData* kbd_data = get_kbd_data();
  IntData* int_data = get_int_data();

  if (kbd_subscribe_int(&kbd_data->bit_no) != 0)
    return 1;

  kbd_data->running = true;

  while( kbd_data->running ) { /* You may want to use a different condition */
      /* Get a request message. */
    switch (int_data->r = get_irq_set(&int_data->irq_set)) {
      case 0xFF: {
          // READY
          handle_kbd_int(&int_data->irq_set, &kbd_data->irq_set);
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

int(kbd_test_poll)() {
  KeyboardData* kbd_data = get_kbd_data();

  kbd_data->running = true;

  while (kbd_data->running) {
    handle_kbd_poll(); 
  }

  if (kbc_restore_interrupts() != 0)
    return 1;

  return 0;
}

int(kbd_test_timed_scan)(uint8_t n) {
  KeyboardData* kbd_data = get_kbd_data();
  TimerData* timer_data = get_timer_data();
  IntData* int_data = get_int_data();

  kbd_data->running = true;

  timer_data->ticks = 0;
  timer_data->limit = get_limit(n);

  kbd_data->size = 0;

  if (kbd_subscribe_int(&kbd_data->bit_no) != 0)
    return 1;
  
  if (timer_subscribe_int(&timer_data->bit_no) != 0) {
    kbd_unsubscribe_int();
    return 1;
  }

  bit_no_to_irq_set(&timer_data->irq_set, timer_data->bit_no);
  bit_no_to_irq_set(&kbd_data->irq_set, kbd_data->bit_no);

  while( kbd_data->running ) { 
    switch (int_data->r = get_irq_set(&int_data->irq_set)) {
      case 0xFF: {
          // READY
          if (int_data->irq_set & kbd_data->irq_set) {
            handle_kbd_int(&int_data->irq_set, &kbd_data->irq_set);
            timer_data->ticks = 0;
          }
          
          if (int_data->irq_set & timer_data->irq_set) {
            handle_timer_int(&int_data->irq_set, inc_ticks, &timer_data->irq_set);

            if (timer_data->ticks >= timer_data->limit) 
              kbd_data->running = false;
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
  if (timer_unsubscribe_int() != 0) return 1;

  return 0;
}
