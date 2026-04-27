// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <stdint.h>
#include <stdio.h>

#include "mouse.h"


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

int get_irq_set(uint32_t *irq_set, int *ipc_status, message *msg) {
    int r = 0;
    if ((r = driver_receive(ANY, msg, ipc_status))) {
        return r;
    }
    if (is_ipc_notify(*ipc_status) && _ENDPOINT_P(msg->m_source) == HARDWARE) {
        *irq_set = msg->m_notify.interrupts;
        return 0xFF; // READY
    }
    return 0; // NOT READY
}

int handle_timer_with_data(uint32_t *irq_set, void *data, void (*func)(void *),  uint32_t *timer_set) {
    if (*irq_set & *timer_set) {
        timer_int_handler();
        func(data);
    }

    return 0;
}

void dec_counter(void *data) {
    CounterData *cd = data;
    cd->counter -= 1; 
}

void inc_counter(void *data) {
    CounterData *cd = data;
    cd->counter += 1; 
}

void reset_counter(void *data) {
    CounterData *cd = data;
    cd->counter = 0; 
}

int (mouse_test_packet)(uint32_t cnt) {   
    int ipc_status, r;
    message msg;
    uint8_t bit_no;

    if (mouse_enable_data_reporting() != 0) return 1;
    if (mouse_subscribe_int(&bit_no) != 0) return 1;
    
    uint32_t mouse_irq_set = BIT(bit_no);
    uint32_t irq_set = 0;
    CounterData cd = {0}; // counts timer interrupts
    cd.counter = cnt;
    while (cd.counter > 0) {
        switch (r = get_irq_set(&irq_set, &ipc_status, &msg)) {
            case 0xFF: {
                // READY
                handle_mouse_with_data(&irq_set, &cd, dec_counter, &mouse_irq_set);
            } break;

            case 0: {
                // NOT READY
                // do nothing
            } break;

            default: {
                // ERROR
                printf("driver_receive failed with: %d", r);
            }
        }
    }

    if (mouse_unsubscribe_int() != 0) return 1;    
    if (mouse_disable_data_reporting() != 0) return 1;

    return 0;
}


int (mouse_test_async)(uint8_t idle_time) {
    int ipc_status, r;
    message msg;
    uint8_t mouse_bit_no, timer_bit_no;

    if (mouse_enable_data_reporting() != 0) {
        return 1;
    }

    if (mouse_subscribe_int(&mouse_bit_no) != 0) return 1;

    if (timer_subscribe_int(&timer_bit_no) != 0) {
        mouse_unsubscribe_int();
        return 1;
    }

    uint32_t mouse_irq_set = BIT(mouse_bit_no);
    uint32_t timer_irq_set = BIT(timer_bit_no);
    // uint32_t timer_counter = 0;                  // counts timer interrupts
    uint32_t idle_ticks = (uint32_t)idle_time * sys_hz();  // total ticks for idle_time seconds
    uint32_t irq_set = 0;
    CounterData cd = {0}; // counts timer interrupts
    while (cd.counter < idle_ticks) {
        switch (r = get_irq_set(&irq_set, &ipc_status, &msg)) {
            case 0xFF: {
                // READY
                handle_timer_with_data(&irq_set, &cd, inc_counter, &timer_irq_set);
                //handle_timer_int(&irq_set, &timer_counter, &timer_irq_set);
                handle_mouse_with_data(&irq_set, &cd, reset_counter, &mouse_irq_set);
            } break;

            case 0: {
                // NOT READY
                // do nothing
            } break;

            default: {
                // ERROR
                printf("driver_receive failed with: %d", r);
            }
        }
    }

    if (timer_unsubscribe_int() != 0) return 1;
    if (mouse_unsubscribe_int() != 0) return 1;
    if (mouse_disable_data_reporting() != 0) return 1;
 
    return 0;
 
}
