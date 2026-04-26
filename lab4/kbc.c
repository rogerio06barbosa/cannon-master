#include "i8042.h"
#include "kbc.h"

int (kbc_read_status)(uint8_t *status) {
    if (status == NULL) return 1;
    return util_sys_inb(STATUS_REG, status); 
}

int (kbc_write_command)(uint8_t port, uint8_t cmd) {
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

int (kbc_read_output)(uint8_t port, uint8_t *data, uint8_t mouse) {
    uint8_t status;
    int tries = 0;

    while (tries < 10) {
        if (util_sys_inb(STATUS_REG, &status) != 0) {
            return 1;
        }

        if (status & OBF) {
            
            if (status & (PARITY_ERR | TIMEOUT_ERR)) {
                printf("KBC Error: Parity or Timeout bit set\n");
                return 1;
            }

            if (mouse && !(status & AUX)) {
                tickdelay(micros_to_ticks(DELAY_US));
                tries++;
                continue;
            }
            if (!mouse && (status & AUX)) {
                tickdelay(micros_to_ticks(DELAY_US));
                tries++;
                continue;
            }

            return util_sys_inb(port, data);
        }

        tickdelay(micros_to_ticks(DELAY_US));
        tries++;
    }

    return 1; 
}
