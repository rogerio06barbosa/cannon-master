#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

static int hook_id = 0;
int timer_count = 0;

int (timer_set_frequency)(uint8_t timer, uint32_t freq) {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int (timer_subscribe_int)(uint8_t *bit_no) {
  *bit_no = BIT(hook_id);
  if(sys_irqsetpolicy(TIMERO_IRQ, IRQ_REENABLE, &hook_id) != OK){
    return 1;
  }
  if(sys_irqenable(&hook_id) != OK){
    return 1;
  }
  return 0;
}

int (timer_unsubscribe_int)() {
  if(sys_irqdisable(&hook_id) != OK){
    return 1;
  }
  if(sys_irqrmpolicy(&hook_id) != OK){
    return 1;
  }
  return 0;
}

void (timer_int_handler)() {
  timer_count++;
  
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}

int (timer_display_conf)(uint8_t timer, uint8_t st,
                        enum timer_status_field field) {
  /* To be implemented by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}
