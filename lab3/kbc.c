#include <lcom/lcf.h>

#include "i8042.h"

static volatile uint8_t scancode = 0;
static volatile bool error = false;
static int kbd_hook_id = 1;

// 1.Read the status register and check if there was some communications error
// 2.Read and store a single scancode byte from the KBC Output Buffer
void (kbc_ih)() {
    error = false;

    uint8_t status_byte;
    uint8_t local_sc;
    if (util_sys_inb(STATUS_REG, &status_byte) != 0) { 
        printf("Error: Cannot read the KBC Status\n");
        error = true;
        return;
    }

    if ((status_byte & PARITY_ERR) != 0) {
        printf("Parity Error - Invalid data\n");
        error = true;
        return;
    }

    if ((status_byte & TIMEOUT_ERR) != 0) {
        printf("Timeout Error - Invalid data\n");
        error = true;
        return;
    }

    if ((status_byte & OBF) != 0) {
        if (util_sys_inb(KBC_OB, &local_sc) != 0) {
            printf("Error: Cannot read Scancodes\n");
            error = true;
        }
        scancode = local_sc;
    }    
    else 
        error = true;
} 

int (kbd_subscribe_int)(uint8_t *bit_no) {
  if (bit_no == NULL) return 1;

  *bit_no = (uint8_t) kbd_hook_id;

  if(sys_irqsetpolicy(IRQ_KBD, IRQ_REENABLE | IRQ_EXCLUSIVE, &kbd_hook_id) != 0)
    return 1;

  return 0;
}

int (kbd_unsubscribe_int)() {
  if(sys_irqrmpolicy(&kbd_hook_id) != 0)
    return 1;

  return 0;
}

int kbc_read_command_byte(uint8_t *cmd) {
    uint8_t status;
    for (int i = 0; i < 10; i++) {
        util_sys_inb(STATUS_REG, &status);
        if ((status & IBF) == 0) {
            sys_outb(STATUS_REG, KBC_READ_CMD);
            
            for (int j = 0; j < 10; j++) {
                util_sys_inb(STATUS_REG, &status);
                if (status & OBF) {
                    return util_sys_inb(KBC_OB, cmd);
                }
                tickdelay(micros_to_ticks(DELAY_US));
            }
        }
        tickdelay(micros_to_ticks(DELAY_US));
    }
    return 1;
}

int kbc_write_command_byte(uint8_t cmd) {
    uint8_t status;
    for (int i = 0; i < 10; i++) {
        util_sys_inb(STATUS_REG, &status);
        if ((status & IBF) == 0) {
            sys_outb(STATUS_REG, KBC_WRITE_CMD); 
            
            for (int j = 0; j < 10; j++) {
                util_sys_inb(STATUS_REG, &status);
                if ((status & IBF) == 0) {
                    return sys_outb(KBC_OB, cmd);
                }
                tickdelay(micros_to_ticks(DELAY_US));
            }
        }
        tickdelay(micros_to_ticks(DELAY_US));
    }
    return 1;
}

uint8_t kbd_get_scancode() {
    return scancode;
}

bool kbd_has_error() {
    return error;
}
