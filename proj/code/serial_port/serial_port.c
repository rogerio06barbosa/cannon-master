#include "serial_port.h"
#include "utils.h"
#include "stdio.h"

static SerialPortData spd = { .hook_id = 6, .head = 0, .tail = 0};

SerialPortData* (get_sp_data)() {
    return &spd;
}

void sp_push_byte(uint8_t byte) {
    int next = (spd.tail + 1) % SP_BUF_SIZE;
    
    if (next != spd.head) { 
        spd.buffer[spd.tail] = byte;
        spd.tail = next;
    }
}

int sp_pop_byte(uint8_t *byte) {
    if (spd.head == spd.tail) return 1;
    
    *byte = spd.buffer[spd.head];
    spd.head = (spd.head + 1) % SP_BUF_SIZE;
    return 0;
}

int (get_lcr)(uint8_t *lcr) {
    return util_sys_inb(COM1_ADDR + SP_LCR, lcr);
}

int (set_bit_rate)(int bit_rate) {
    uint8_t lcr;
    get_lcr(&lcr);

    if (sys_outb(COM1_ADDR + SP_LCR, lcr | LCR_DLAB)) {
        printf("bit rate\n");
        return 1;
    }

    uint8_t msb, lsb;
    util_get_MSB(FIXED_FREQ / bit_rate, &msb);
    util_get_LSB(FIXED_FREQ / bit_rate, &lsb);

    sys_outb(COM1_ADDR + SP_DLM, msb);
    sys_outb(COM1_ADDR + SP_DLL, lsb);

    return sys_outb(COM1_ADDR + SP_LCR, lcr & ~LCR_DLAB);
}

int (setup_lcr)(int len, int stop) {
    uint8_t lcr = 0x00;
    get_lcr(&lcr);

    switch (len) {
        case 5:
            break;
        case 6:
            lcr = lcr | LCR_WORD_LEN_6;
            break;
        case 7:
            lcr = lcr | LCR_WORD_LEN_7;
            break;
        case 8:
            lcr = lcr | LCR_WORD_LEN_8;
            break;
        default:
            break;
    }

    switch (stop) {
        case 1:
            break;
        case 2:
            lcr = lcr | LCR_STOP_2;
            break;
        default:
            break;
    }

    lcr = lcr | LCR_PARITY_EVEN;

    return sys_outb(COM1_ADDR + SP_LCR, lcr);
}

int (get_ier)(uint8_t *p) {
    return util_sys_inb(COM1_ADDR + SP_IER, p);
}

int (ier_enable_receive)() {
    uint8_t ier = 0x00;
    ier = ier | IER_ENREC_INT;
    return sys_outb(COM1_ADDR + SP_IER, ier);
}

int (sp_subscribe_int)(uint8_t *bit_no) {
    *bit_no = BIT(spd.hook_id);
    return sys_irqsetpolicy(COM1_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &spd.hook_id);
}

int (set_fcr)(uint8_t fcr) {
    if (sys_outb(COM1_ADDR + SP_FCR, fcr))
        return 1;

    return 0;
}

int (fifo_en)() {
    uint8_t fcr = 0x00;
    fcr = fcr | FCR_EN_1;

    return set_fcr(fcr);
}

int (get_lsr)(uint8_t *lsr) {
    return util_sys_inb(COM1_ADDR + SP_LSR, lsr);
}

int (send_char)(uint8_t char_send) {
    uint8_t lsr;

    do {
        if (get_lsr(&lsr)) return 1;
    } while (!(lsr & LSR_THR)); 

    if (sys_outb(COM1_ADDR, char_send)) {
        printf("send error\n");
        return 1;
    }

    return 0;
}

int (read_char)(uint8_t *char_rec) {
    uint8_t lsr;
    if (get_lsr(&lsr)) return 1;

    if (lsr & LSR_DATA_READY) { 
        return util_sys_inb(COM1_ADDR, char_rec); 
        return 0;
    }
    
    return 1; 
}

int (sp_unsubscribe_int)() {
    sys_irqrmpolicy(&spd.hook_id);

    if (set_fcr(0x00)) return 1;

    uint8_t ier;
    get_ier(&ier);

    if (sys_outb(COM1_ADDR + SP_IER, ier & IER_CLEAR_INT_MASK)) return 0;

    return 0;
}

int (ier_enable_transmit)() {
    uint8_t ier;
    if (get_ier(&ier)) return 1;
    
    ier = ier | IER_ENTX_INT;
    
    return sys_outb(COM1_ADDR + SP_IER, ier);
}

void (sp_ih)() {
    uint8_t lsr;
    
    while (true) {
        if (get_lsr(&lsr) != 0) break;

        if (lsr & LSR_DATA_READY) {
            uint8_t data;
            if (util_sys_inb(COM1_ADDR + SP_RBR, &data) == 0) {
                sp_push_byte(data); 
            }
        } else {
            // BUFFER IS EMPTY
            break; 
        }
    }
}

int (setup_sp)() {
    uint8_t bit_no = 0;

    if (fifo_en()) {
        printf("fifo error\n");
        return 1;
    }
    if (set_bit_rate(SP_DEFAULT_BIT_RATE)) {
        printf("bit rate error\n");
        return 1;
    }
    if (setup_lcr(SP_DEFAULT_WORD_LEN, SP_DEFAULT_STOP_BITS)) {
        printf("lcr error\n");
        return 1;
    }
    if (ier_enable_receive()) {
        printf("ier rec error\n");
        return 1;
    }
    /*
    if (ier_enable_transmit()) {
        printf("transmit error\n");
        return 1;
    }
    */
    if (sp_subscribe_int(&bit_no)) {
        printf("sp subscribe error\n");
        return 1;
    }

    return 0;
}
