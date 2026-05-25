#ifndef _LCOM_KBC_H_
#define _LCOM_KBC_H_

#include <lcom/lcf.h>

#include "i8042.h"

typedef struct {
    uint8_t status;
    uint8_t data;  
    bool error; //= false
} KbcData;

KbcData* (get_kbc_data)();

int (kbc_read_status)(uint8_t *status);
int (kbc_write)(uint8_t port, uint8_t cmd);
int (kbc_read)(uint8_t port, uint8_t *data, uint8_t mouse);
int (kbc_read_cmd)(uint8_t *cmd);
int (kbc_write_cmd)(uint8_t cmd);
int (kbc_restore_interrupts)();

#endif /* _LCOM_KBC_H */
