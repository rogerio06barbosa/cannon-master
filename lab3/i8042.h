#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#include <lcom/lcf.h>

#define STATUS_REG 0x64
#define KBC_OB 0x60
#define PARITY_ERR 0x80
#define TIMEOUT_ERR 0x40
#define OBF 0x1
#define MAKE_BREAK BIT(7)
#define ESC_KEY_BREAK 0x81

#endif /* _LCOM_I8042_H */
