#include "int.h"

/*
static SystemData system_data;

SystemData* (get_system_data)() {
    return &system_data;
}
*/

static IntData id;

IntData* (get_int_data)() {
    return &id;
}

int (get_irq_set)(uint32_t *irq_set) {

    id.r = 0;
    if ((id.r = driver_receive(ANY, &id.msg, &id.ipc_status))) {
        return id.r;
    }
    if (is_ipc_notify(id.ipc_status) && _ENDPOINT_P(id.msg.m_source) == HARDWARE) {
        *irq_set = id.msg.m_notify.interrupts;
        return 0xFF; // READY
    }
    return 0; // NOT READY
}

void (bit_no_to_irq_set)(uint32_t *irq_set, uint8_t bit_no) {
    *irq_set = BIT(bit_no);
}
