#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#include <lcom/lcf.h>

#define STATUS_REG 0x64
#define KBC_OB 0x60

#define PARITY_ERR 0x80
#define TIMEOUT_ERR 0x40
#define IBF BIT(1)
#define OBF 0x1

#define MAKE_BREAK BIT(7)
#define ESC_KEY_BREAK 0x81
#define PREFIX_SPECIAL_KEYS 0xE0

#define KBC_READ_CMD 0x20
#define KBC_WRITE_CMD 0x60

#define IRQ_KBD 1
#define IRQ_SET_KBD BIT(1)

#define DELAY_US 20000

#endif /* _LCOM_I8042_H */
