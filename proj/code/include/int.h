#ifndef _LCOM_DATA_H_
#define _LCOM_DATA_H_

#include <lcom/lcf.h>
#include <stdio.h>
#include <stdint.h>

typedef struct {
    int ipc_status;
    message msg;
    int r;
    uint32_t irq_set;
} IntData;

IntData* (get_int_data)();

int (get_irq_set)(uint32_t *irq_set);
void (bit_no_to_irq_set)(uint32_t *irq_set, uint8_t bit_no);

#endif /* _LCOM_DATA_H */
