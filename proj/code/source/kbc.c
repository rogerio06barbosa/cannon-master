#include "kbc.h" 

static KbcData kbcd;

KbcData* (get_kbc_data)() {
    return &kbcd;
}

int (kbc_read_status)(uint8_t *status) {
    return util_sys_inb(STATUS_REG, status);
}

int (kbc_write)(uint8_t port, uint8_t cmd) {
    uint8_t status;

    for (int i = 0; i < 10; i++) {
        if (kbc_read_status(&status) != 0) return 1;

        if (!(status & IBF)) {
            return sys_outb(port, cmd);
        }

        tickdelay(micros_to_ticks(DELAY_US));
    }
    return 1;
}

int (kbc_read)(uint8_t port, uint8_t *data, uint8_t driver) {
    uint8_t status;

    for (int i = 0; i < 10; i++) {
        if (kbc_read_status(&status) != 0) return 1;

        if (status & OBF) {
            if (status & (PARITY_ERR | TIMEOUT_ERR)) return 1;
            
            if (driver ? (status & AUX) : !(status & AUX)) {
                return util_sys_inb(port, data);
            }
        }

        tickdelay(micros_to_ticks(DELAY_US));
    }
    return 1;
}

int (kbc_read_cmd)(uint8_t *cmd) {
    if (kbc_write(STATUS_REG, KBC_READ_CMD) != 0) return 1;
    return kbc_read(KBC_OB, cmd, false);
}

int (kbc_write_cmd)(uint8_t cmd) {
    if (kbc_write(STATUS_REG, KBC_WRITE_CMD) != 0) return 1;    
    return kbc_write(KBC_OB, cmd);
}

int (kbc_restore_interrupts)() {
    uint8_t cmd;
    if (kbc_read_cmd(&cmd) != 0) return 1;
    cmd |= BIT(0);
    if (kbc_write_cmd(cmd) != 0) return 1;
    return 0;
}
