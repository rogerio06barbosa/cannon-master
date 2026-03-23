#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {

  if (freq == 0) return 1;

  uint8_t st;
  if (timer_get_config(timer, &st) != 0) return 1;

  uint8_t timer_sel;
  switch(timer){
    case 0: timer_sel = TIMER_SEL0;break;
    case 1: timer_sel = TIMER_SEL1;break;
    case 2: timer_sel = TIMER_SEL2;break;
    default: return 1;
  }

  uint8_t control_word = (st & 0x0F);

  control_word |= TIMER_LSB_MSB;
  control_word |= timer_sel;

  if (sys_outb(TIMER_CTRL, control_word) != 0) return 1;

  uint32_t divisor = TIMER_FREQ / freq;

  uint8_t lsb = divisor & 0xFF;
  uint8_t msb = (divisor >> 8) & 0xFF;

  uint16_t timer_port;
  switch(timer){
    case 0: timer_port = TIMER_0; break;
    case 1: timer_port = TIMER_1; break;
    case 2: timer_port = TIMER_2; break;
    default: return 1;
  }

  if (sys_outb(timer_port, lsb) != 0) return 1;
  if (sys_outb(timer_port, msb) != 0) return 1;

  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
    /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int (timer_unsubscribe_int)() {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

void (timer_int_handler)() {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  /* To be implemented by the students */
<<<<<<< HEAD
  if (timer > 2 || st == NULL)
    return 1;

  uint8_t read_back = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);
  if (sys_outb(TIMER_CTRL, read_back) == 1)
    return 1;

  if (util_sys_inb(TIMER_0 + timer, st) == 1)
    return 1;  
  
  return 0;
=======
  printf("%s is not yet implemented!\n", __func__);

  return 1;
>>>>>>> timer_frequency
}

int (timer_display_conf)(uint8_t timer, uint8_t st,
                        enum timer_status_field field) {
  /* To be implemented by the students */
<<<<<<< HEAD
  union timer_status_field_val conf;

  switch (field) {
    case tsf_all: {      /* Display status byte, in hexadecimal */
      conf.byte = st;
      if (timer_print_config(timer, field, conf) != 0)
        return 1;

      break;
    }  
    case tsf_initial: {    /* Display the initialization mode only */
      conf.in_mode = (st & TIMER_LSB_MSB) >> 4;
      if (timer_print_config(timer, field, conf) != 0)
        return 1;

      break;
    }  
    case tsf_mode: {       /* Display the counting mode, only */
      conf.count_mode = (st & (BIT(3) | BIT(2) | BIT(1))) >> 1;
      if (timer_print_config(timer, field, conf) != 0)
        return 1;

      break;
    }  
    case tsf_base: {       /* Display the counting base, only */
      conf.bcd = st & TIMER_BCD;
      if (timer_print_config(timer, field, conf) != 0)
        return 1;
      break;
    }  
    default:
      return 1;
  }
              
  return 0;            
=======
  printf("%s is not yet implemented!\n", __func__);

  return 1;
>>>>>>> timer_frequency
}
