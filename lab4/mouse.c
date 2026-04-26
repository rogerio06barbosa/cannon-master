#include "i8042.h"
#include "mouse.h"
#include "kbc.h"

static volatile uint8_t scancode = 0;
static volatile bool error = false;
static int mouse_hook_id = 2;
static uint8_t packet_bytes[3];
static uint8_t byte_index = 0;

void (mouse_ih)() {
  uint8_t status;
    if (util_sys_inb(STATUS_REG, &status) != 0) return;

    if (status & OBF) {
        uint8_t data;
        if (util_sys_inb(KBC_OB, &data) == 0) {
            if (status & (PARITY_ERR | TIMEOUT_ERR)) {
                error = true;
                return;
            }
            
            if (byte_index == 0 && !(data & BIT(3))) return;

            packet_bytes[byte_index++] = data;
            error = false;
        }
    }
}

bool (mouse_packet_ready)() {
    return byte_index == 3;
}

void (mouse_get_packet)(struct packet *p) {
    mouse_parse_packet(packet_bytes, p);
    byte_index = 0; 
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

int (mouse_write_command)(uint8_t cmd) {
    uint8_t response;

    for (int i = 0; i < 10; i++) {
        if (kbc_write_command(STATUS_REG, KBC_WRITE_MOUSE_CMD) != 0) return 1;
        
        if (kbc_write_command(KBC_OB, cmd) != 0) return 1;
        
        tickdelay(micros_to_ticks(DELAY_US));
        if (util_sys_inb(KBC_OB, &response) != 0) return 1;
        
        if (response == KBC_ACK) return 0;
        if (response == KBC_NACK) continue; 
        return 1;
    }

    return 1;
}

int mouse_disable_data_reporting() {
    return mouse_write_command(MOUSE_DISABLE_DR);
}

uint8_t mouse_get_scancode() {
    return scancode;
}

bool mouse_has_error() {
    return error;
}
