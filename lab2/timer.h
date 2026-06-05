#ifndef _LCOM_TIMER_H_
#define _LCOM_TIMER_H_

#include <lcom/lcf.h>
#include <stdio.h>
#include <stdint.h>

#include "i8254.h"
#include "utils.h"
#include "int.h"

typedef struct {
    uint8_t status;
    int hook_id; //= 0;
    uint32_t irq_set;
    uint8_t bit_no;  
    uint32_t ticks; //= 0;
    uint32_t limit; //= n * sys_hz();
} TimerData;

typedef struct {
    uint32_t counter;
} CounterData;

typedef struct {
    uint32_t idle_ticks;
} TicksData;

TimerData* (get_timer_data)();
CounterData* (get_counter_data)();
TicksData* (get_ticks_data)();

int (handle_timer_int_cb)(callback_t f, UserData data, uint32_t *irq_set, uint32_t *timer_set);

int (timer_set_frequency)(uint8_t timer, uint32_t freq);
int (timer_subscribe_int)(uint8_t *bit_no);
int (timer_unsubscribe_int)();
void (timer_int_handler)();
int (timer_get_conf)(uint8_t timer, uint8_t *st);
int (timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field);
int (handle_timer_int)(uint32_t *irq_set, void (*func)(),  uint32_t *timer_set);
int (print_elapsed_time)(uint32_t *irq_set, uint32_t *timer_set);
uint32_t (get_idle_ticks)(uint8_t idle_time);
int (timer_loop_condition)(uint8_t time);
uint32_t (get_limit)(uint8_t n);
void (dec_ticks)();
void (inc_ticks)();
void (reset_ticks)();
void (dec_counter)();
void (inc_counter)();
void (reset_counter)();

#endif /* _LCOM_TIMER_H */
