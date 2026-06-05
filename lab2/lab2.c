#include <lcom/lcf.h>
#include <lcom/lab2.h>

#include <stdbool.h>
#include <stdint.h>

#include "timer.h"

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/shared/lab2/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/shared/lab2/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(timer_test_read_config)(uint8_t timer, enum timer_status_field field) {
  TimerData* timer_data = get_timer_data();

  if (timer_get_conf(timer, &timer_data->status) != 0) {
        return 1;
    }
  if (timer_display_conf(timer, timer_data->status, field) != 0) {
        return 1;
    }
  return 0;
}

int(timer_test_time_base)(uint8_t timer, uint32_t freq) {

  if (timer_set_frequency(timer, freq) != 0) return 1;

  return 0;
}

int(timer_test_int)(uint8_t time) {
  TimerData* timer_data = get_timer_data();
  IntData* int_data = get_int_data();

  if (timer_subscribe_int(&timer_data->bit_no) != 0) {
    return 1;
  }

  bit_no_to_irq_set(&timer_data->irq_set, timer_data->bit_no);

  while (timer_loop_condition(time)) {
    switch (int_data->r = get_irq_set(&int_data->irq_set)) {
      case 0xFF: {
          // READY
          handle_timer_int(&int_data->irq_set, NULL, &timer_data->irq_set);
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
  
  if (timer_unsubscribe_int() != 0) return 1;
  
  return 0;
}
