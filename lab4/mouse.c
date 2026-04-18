#include <lcom/lcf.h>

#include "i8042.h"
#include "mouse.h"

static volatile uint8_t scancode = 0;
static volatile bool error = false;
static int mouse_hook_id = 2;

void (mouse_ih)(){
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
    
    if ((status_byte & OBF) != 0 && (status_byte & AUX) != 0) {
        if (util_sys_inb(KBC_OB, &local_sc) != 0) {
            printf("Error: Cannot read Scancodes\n");
            error = true;
        }
        scancode = local_sc;
    }    
    else 
        error = true;
} 

int (mouse_subscribe_int)(uint8_t *bit_no) {
  if (bit_no == NULL) return 1;

  *bit_no = (uint8_t) mouse_hook_id;

  if(sys_irqsetpolicy(IRQ_MOUSE, IRQ_REENABLE | IRQ_EXCLUSIVE, &mouse_hook_id) != 0)
    return 1;

  return 0;
}

int (mouse_unsubscribe_int)() {
  if(sys_irqrmpolicy(&mouse_hook_id) != 0)
    return 1;

  return 0;
}

void (mouse_parse_packet)(uint8_t *packet, struct packet *p) {
    for (int i = 0; i < 3; i++) {
        p->bytes[i] = packet[i];
    }

    p->lb = packet[0] & BIT(0);
    p->rb = packet[0] & BIT(1);
    p->mb = packet[0] & BIT(2);

    p->x_ov = packet[0] & BIT(6);
    p->y_ov = packet[0] & BIT(7);

    p->delta_x = (packet[0] & BIT(4)) ? (0xFF00 | packet[1]) : packet[1];
    p->delta_y = (packet[0] & BIT(5)) ? (0xFF00 | packet[2]) : packet[2];
}

uint8_t mouse_get_scancode() {
    return scancode;
}

bool mouse_has_error() {
    return error;
}

static int mouse_write_command(uint8_t cmd) {
    uint8_t status;
 
    // Wait for IBF to clear before writing 0xD4
    do {
        if (util_sys_inb(STATUS_REG, &status) != 0) return 1;
    } while (status & IBF);
 
    if (sys_outb(STATUS_REG, KBC_WRITE_MOUSE_CMD) != 0) return 1;
 
    // Wait for IBF to clear before writing the command byte
    do {
        if (util_sys_inb(STATUS_REG, &status) != 0) return 1;
    } while (status & IBF);
 
    if (sys_outb(KBC_OB, cmd) != 0) return 1;
 
    // Wait for and consume the ACK byte from the mouse
    uint8_t ack;
    int tries = 0;
    do {
        tickdelay(micros_to_ticks(DELAY_US));
        if (util_sys_inb(STATUS_REG, &status) != 0) return 1;
        if (++tries > 10) return 1;
    } while (!(status & OBF));
 
    if (util_sys_inb(KBC_OB, &ack) != 0) return 1;
    if (ack != KBC_ACK) return 1;
 
    return 0;
}

int mouse_disable_data_reporting() {
    return mouse_write_command(MOUSE_DISABLE_DR);
}
