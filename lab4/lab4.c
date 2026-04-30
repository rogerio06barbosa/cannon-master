// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <stdint.h>
#include <stdio.h>

#include "mouse.h"
#include "../lab2/int.h"


// Any header files included below this line should have been created by you

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need/ it]
  lcf_trace_calls("/home/lcom/labs/lab4/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab4/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int (mouse_test_packet)(uint32_t cnt) { 
    MouseData* mouse_data = get_mouse_data();
    IntData* int_data = get_int_data();
    CounterData* counter_data = get_counter_data();

    if (mouse_enable_data_reporting() != 0) return 1;
    if (mouse_subscribe_int(&mouse_data->bit_no) != 0) return 1;
    
    bit_no_to_irq_set(&mouse_data->irq_set, mouse_data->bit_no);
    int_data->irq_set = 0;
    counter_data->counter = cnt;

    while (counter_data->counter > 0) {
        switch (int_data->r = get_irq_set(&int_data->irq_set)) {
            case 0xFF: {
                // READY
                handle_mouse(&int_data->irq_set, dec_counter, &mouse_data->irq_set);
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

    if (mouse_unsubscribe_int() != 0) return 1;    
    if (mouse_disable_data_reporting() != 0) return 1;

    return 0;
}


int (mouse_test_async)(uint8_t idle_time) {
    MouseData* mouse_data = get_mouse_data();
    TimerData* timer_data = get_timer_data();
    IntData* int_data = get_int_data();
    CounterData* counter_data = get_counter_data();
    TicksData* ticks_data = get_ticks_data();

    if (mouse_enable_data_reporting() != 0) {
        return 1;
    }

    if (mouse_subscribe_int(&mouse_data->bit_no) != 0) return 1;

    if (timer_subscribe_int(&timer_data->bit_no) != 0) {
        mouse_unsubscribe_int();
        return 1;
    }

    bit_no_to_irq_set(&mouse_data->irq_set, mouse_data->bit_no);    
    bit_no_to_irq_set(&timer_data->irq_set, timer_data->bit_no);
    
    counter_data->counter = 0; // counts timer interrupts                  
    ticks_data->idle_ticks = get_idle_ticks(idle_time);  // total ticks for idle_time seconds
    int_data->irq_set = 0;

    while (counter_data->counter < ticks_data->idle_ticks) {
        switch (int_data->r = get_irq_set(&int_data->irq_set)) {
            case 0xFF: {
                // READY
                printf("Counter 1: %d\n", counter_data->counter);
                handle_timer(&int_data->irq_set, inc_counter, &timer_data->irq_set);
                printf("Counter 2: %d\n", counter_data->counter);
                if (handle_mouse(&int_data->irq_set, reset_counter, &mouse_data->irq_set)) continue;
                printf("Counter 3: %d\n", counter_data->counter);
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
    if (mouse_unsubscribe_int() != 0) return 1;
    if (mouse_disable_data_reporting() != 0) return 1;
 
    return 0; 
}
