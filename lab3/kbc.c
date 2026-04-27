#include "i8042.h"
#include "kbc.h" 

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

    if ((status_byte & OBF) != 1) {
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

/*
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
*/
