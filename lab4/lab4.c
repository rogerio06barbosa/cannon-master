// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <stdint.h>
#include <stdio.h>

#include "i8042.h"
#include "mouse.h"
#include "kbc.h"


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
    int ipc_status, r;
    message msg;
    uint8_t bit_no;

    if (mouse_subscribe_int(&bit_no) != 0) return 1;
    if (mouse_enable_data_reporting() != 0) return 1;

    uint32_t irq_set = BIT(bit_no);

    while (cnt > 0) {
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            printf("driver_receive failed with: %d", r);
            continue;
        }
        if (is_ipc_notify(ipc_status) && _ENDPOINT_P(msg.m_source) == HARDWARE) {
            if (msg.m_notify.interrupts & irq_set) {
                mouse_ih();

                if (mouse_has_error()) continue;
                
                if (mouse_packet_ready()) {
                    struct packet p;
                    mouse_get_packet(&p);
                    mouse_print_packet(&p);
                    cnt--;
                }
            }
        }
    }

    if (mouse_disable_data_reporting() != 0) return 1;
    if (mouse_unsubscribe_int() != 0) return 1;

    return 0;
}

int (mouse_test_async)(uint8_t idle_time) {
    int ipc_status, r;
    message msg;
    uint8_t mouse_bit_no, timer_bit_no;

    if (mouse_subscribe_int(&mouse_bit_no) != 0) return 1;

    if (timer_subscribe_int(&timer_bit_no) != 0) {
        mouse_unsubscribe_int();
        return 1;
    }

    if (mouse_enable_data_reporting() != 0) {
        timer_unsubscribe_int();
        mouse_unsubscribe_int();
        return 1;
    }

    uint32_t mouse_irq_set = BIT(mouse_bit_no);
    uint32_t timer_irq_set = BIT(timer_bit_no);
    uint32_t timer_counter = 0;                  // counts timer interrupts
    uint32_t idle_ticks = (uint32_t)idle_time * sys_hz();  // total ticks for idle_time seconds

    while (timer_counter < idle_ticks) {
        if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            printf("driver_receive failed with: %d", r);
            continue;
        }
        if (is_ipc_notify(ipc_status) && _ENDPOINT_P(msg.m_source) == HARDWARE) {
            
            if (msg.m_notify.interrupts & timer_irq_set) {
                timer_int_handler();
                timer_counter++;
            }

            if (msg.m_notify.interrupts & mouse_irq_set) {
                mouse_ih();

                if (mouse_has_error()) continue;

                if (mouse_packet_ready()) {
                    struct packet p;
                    mouse_get_packet(&p);
                    mouse_print_packet(&p);
                    
                    timer_counter = 0;
                }
            }
        }
    }

    if (mouse_disable_data_reporting() != 0) return 1;
    if (timer_unsubscribe_int() != 0) return 1;
    if (mouse_unsubscribe_int() != 0) return 1;

    return 0;
 
}
