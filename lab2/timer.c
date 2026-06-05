#include "timer.h"

static TimerData td;  
static CounterData cd;  
static TicksData tckd;  

TimerData* (get_timer_data)() {
  return &td;
}

CounterData* (get_counter_data)() {
  return &cd;
}

TicksData* (get_ticks_data)() {
  return &tckd;
}

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {

  if (freq == 0) return 1;

  uint8_t st;
  if (timer_get_conf(timer, &st) != 0) return 1;

  uint8_t timer_sel = TIMER_SEL0 + timer;

  uint8_t control_word = (st & 0x0F);

  control_word |= TIMER_LSB_MSB;
  control_word |= timer_sel;

  if (sys_outb(TIMER_CTRL, control_word) != 0) return 1;

  uint32_t divisor = TIMER_FREQ / freq;

  uint8_t lsb = divisor & 0xFF;
  uint8_t msb = (divisor >> 8) & 0xFF;

  uint16_t timer_port = TIMER_0 + timer;

  if (sys_outb(timer_port, lsb) != 0) return 1;
  if (sys_outb(timer_port, msb) != 0) return 1;

  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
  if (bit_no == NULL) return 1;

  td.hook_id = 0;

  *bit_no = (uint8_t) td.hook_id;

  if(sys_irqsetpolicy(TIMER0_IRQ, IRQ_REENABLE, &td.hook_id) != OK)
    return 1;

  return 0;
}

int (timer_unsubscribe_int)() {
  if(sys_irqrmpolicy(&td.hook_id) != OK)
    return 1;

  return 0;
}

void (timer_ih)() {
  cd.counter++;
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  if (timer > 2 || st == NULL)
    return 1;

  uint8_t read_back = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);
  if (sys_outb(TIMER_CTRL, read_back) == 1)
    return 1;

  if (util_sys_inb(TIMER_0 + timer, st) == 1)
    return 1;  
  
  return 0;
}

int (timer_display_conf)(uint8_t timer, uint8_t st,
                        enum timer_status_field field) {

  union timer_status_field_val conf;

  switch (field) {
    case tsf_all: {
      conf.byte = st;
      if (timer_print_config(timer, field, conf) != 0)
        return 1;
      break;
    }  

    case tsf_initial: {
      conf.in_mode = (st & TIMER_LSB_MSB) >> 4;
      if (timer_print_config(timer, field, conf) != 0)
        return 1;
      break;
    }  

    case tsf_mode: {
      conf.count_mode = (st & (BIT(3) | BIT(2) | BIT(1))) >> 1;
      if (timer_print_config(timer, field, conf) != 0)
        return 1;
      break;
    }  

    case tsf_base: {
      conf.bcd = st & TIMER_BCD;
      if (timer_print_config(timer, field, conf) != 0)
        return 1;
      break;
    }  

    default:
      return 1;
  }


  return 0;
}

int (handle_timer_int)(uint32_t *irq_set, void (*func)(),  uint32_t *timer_set) {
    if (*irq_set & *timer_set) {
        timer_ih();

        if (func != NULL) func();
        
        return 0;
    }

    return 1;
}

int (print_elapsed_time)(uint32_t *irq_set, uint32_t *timer_set) {
    handle_timer_int(irq_set, NULL, timer_set);

     if (cd.counter % 60 == 0)
        timer_print_elapsed_time();

    return 0;
}

uint32_t (get_idle_ticks)(uint8_t idle_time) {
  return idle_time * sys_hz();
}

int (timer_loop_condition)(uint8_t time) {
  return cd.counter < time * 60;
}

uint32_t (get_limit)(uint8_t n) {
  return n * sys_hz();
}

void (dec_ticks)() {
    tckd.idle_ticks -= 1; 
}

void (inc_ticks)() {
    tckd.idle_ticks += 1; 
}

void (reset_ticks)() {
    tckd.idle_ticks = 0; 
}

void (dec_counter)() {
    cd.counter -= 1; 
}

void (inc_counter)() {
    cd.counter += 1; 
}

void (reset_counter)() {
    cd.counter = 0; 
}

int (handle_timer_int_cb)(callback_t f, UserData data, uint32_t *irq_set, uint32_t *timer_set) {
    if (handle_timer_int(irq_set, NULL, timer_set))
      return 1;

    if (f != NULL) {
        if (f((DriverData) &td, data) != 0) {
            return 1; 
        }
    }

    return 0;
}
