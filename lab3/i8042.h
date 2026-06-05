#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#include <lcom/lcf.h>

#define STATUS_REG 0x64
#define KBC_OB 0x60

#define PARITY_ERR 0x80
#define TIMEOUT_ERR 0x40
#define OBF BIT(0)
#define IBF BIT(1)
#define AUX BIT(5)

#define MAKE_BREAK BIT(7)
#define ESC_KEY_BREAK 0x81
#define PREFIX_SPECIAL_KEYS 0xE0

#define W_KEY_MAKE    0x11
#define A_KEY_MAKE    0x1E
#define S_KEY_MAKE    0x1F
#define D_KEY_MAKE    0x20

#define ENTER_KEY_MAKE 0x1C
#define SPACE_KEY_MAKE 0x39

#define ARROW_UP_MAKE    0x48
#define ARROW_DOWN_MAKE  0x50
#define ARROW_LEFT_MAKE  0x4B
#define ARROW_RIGHT_MAKE 0x4D

#define IRQ_KBD 1
#define IRQ_MOUSE 12
#define IRQ_SET_KBD BIT(1)
#define IRQ_SET_MOUSE BIT(12)

#define DELAY_US 20000

#define KBC_WRITE_MOUSE_CMD 0xD4 
#define KBC_READ_CMD 0x20 
#define KBC_WRITE_CMD 0x60

#define MOUSE_DISABLE_DR 0xF5 
#define MOUSE_ENABLE_DR 0xF4  

#define KBC_ACK 0xFA  
#define KBC_NACK 0xFE  

#endif /* _LCOM_I8042_H */
