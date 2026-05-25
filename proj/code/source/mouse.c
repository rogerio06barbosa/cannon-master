#include "mouse.h"

static MouseData md;

MouseData* (get_mouse_data)() {
    return &md;
}

void (mouse_ih)() {
    KbcData* kbc_data = get_kbc_data();

    uint8_t status;

    if (util_sys_inb(STATUS_REG, &status) != 0) return;

    if (status & OBF) {
        uint8_t data;
        if (util_sys_inb(KBC_OB, &data) == 0) {
            if (status & (PARITY_ERR | TIMEOUT_ERR)) {
                kbc_data->error = true;
                return;
            }
            
            if (md.byte_index == 0 && !(data & BIT(3))) return;

            md.packet_bytes[md.byte_index++] = data;
            kbc_data->error = false;
        }
    }
}

bool (mouse_packet_ready)() {
    return md.byte_index == 3;
}

void (mouse_get_packet)(struct packet *p) {
    mouse_parse_packet(md.packet_bytes, p);
    md.byte_index = 0; 
}

int (mouse_subscribe_int)(uint8_t *bit_no) {
    md.hook_id = 2;
    
    *bit_no = (uint8_t) md.hook_id;

    if(sys_irqsetpolicy(IRQ_MOUSE, IRQ_REENABLE | IRQ_EXCLUSIVE, &md.hook_id) != 0)
        return 1;

    return 0;
}

int (mouse_unsubscribe_int)() {
    if(sys_irqrmpolicy(&md.hook_id) != 0)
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
        if (kbc_write(STATUS_REG, KBC_WRITE_MOUSE_CMD) != 0) return 1;
        if (kbc_write(KBC_OB, cmd) != 0) return 1;
        
        tickdelay(micros_to_ticks(DELAY_US));
        if (util_sys_inb(KBC_OB, &response) != 0) return 1;
        
        if (response == KBC_ACK) return 0;
        if (response == KBC_NACK) continue; 
        return 1;
    }

    return 1;
}

int (mouse_disable_data_reporting)() {
    return mouse_write_command(MOUSE_DISABLE_DR);
}

uint8_t (mouse_get_scancode)() {
    return md.scancode;
}

bool (mouse_has_error)() {
    KbcData* kbc_data = get_kbc_data();
    return kbc_data->error;
}

int (print_packet_int)(uint32_t *irq_set, void (*func)(),  uint32_t *mouse_set) {
    if (*irq_set & *mouse_set) {
        mouse_ih(); 

        if (mouse_has_error()) return 1;
        
        if (mouse_packet_ready()) {
            struct packet p;
            mouse_get_packet(&p);
            mouse_print_packet(&p);

            if (func != NULL) func(); 
        }
    }    
    
    return 0; 
}

int (handle_mouse_int)(uint32_t *irq_set, void (*func)(),  uint32_t *mouse_set) {
    if (*irq_set & *mouse_set) {
        mouse_ih(); 

        if (mouse_has_error()) return 1;
        
        if (mouse_packet_ready()) {
            mouse_get_packet(&md.p);

            if (func != NULL) func(); 
        }
    }    
    
    return 0; 
}

int (handle_mouse_int_cb)(callback_t f, UserData data, uint32_t *irq_set, uint32_t *mouse_set) {
    if (handle_mouse_int(irq_set, NULL, mouse_set))
        return 1;

    if (f != NULL) {
        if (f((DriverData) &md, data) != 0) {
            return 1; 
        }
    }

    return 0;
}
