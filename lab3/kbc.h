#ifndef _LCOM_KBC_H_
#define _LCOM_KBC_H_

#include <lcom/lcf.h>

void (kbc_ih)();
int (kbc_read_status)(uint8_t *status);
int (kbc_write_command)(uint8_t port, uint8_t cmd);
int (kbc_read_output)(uint8_t port, uint8_t *data, uint8_t mouse);
int kbc_read_command_byte(uint8_t *cmd);
int kbc_write_command_byte(uint8_t cmd);

#endif /* _LCOM_KBC_H */
