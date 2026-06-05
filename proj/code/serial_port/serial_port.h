#ifndef _SERIAL_PORT_H_
#define _SERIAL_PORT_H_

#include <lcom/lcf.h>

// Serial Port Constants
#define COM1_IRQ 4       
#define COM1_ADDR 0x3F8  
#define FIXED_FREQ 115200
#define SP_DEFAULT_WORD_LEN  8 
#define SP_DEFAULT_STOP_BITS 1      
#define SP_DEFAULT_BIT_RATE  115200

// Registers Offsets
#define SP_RBR 0       
#define SP_THR 0       
#define SP_DLL 0       
#define SP_DLM 1       
#define SP_IER 1       
#define SP_IIR 2       
#define SP_FCR 2       
#define SP_LCR 3       
#define SP_LSR 5       

// LCR (Line Control Register) Bits
#define LCR_WORD_LEN_5 0x00    
#define LCR_WORD_LEN_6 BIT(0)  
#define LCR_WORD_LEN_7 BIT(1)  
#define LCR_WORD_LEN_8 (BIT(0) | BIT(1)) 
#define LCR_STOP_2 BIT(2)  
#define LCR_PARITY_EVEN (BIT(3) | BIT(4)) 
#define LCR_DLAB BIT(7)  

// IER (Interrup Enable Register) Bits
#define IER_ENREC_INT BIT(0)  
#define IER_ENTX_INT BIT(1)  
#define IER_CLEAR_INT_MASK 0xF8

// FCR (FIFO Control Register) Bit
#define FCR_EN_1 BIT(0)  

// LSR (Line Status Register) Bits
#define LSR_DATA_READY BIT(0)  
#define LSR_THR BIT(5)  

// IIR (Interrupt Identification Register) Bits
#define IIR_INT_NOT_PENDING BIT(0)  
#define IIR_INT_ID_MASK (BIT(1) | BIT(2) | BIT(3)) 
#define IIR_INT_THR_EMPTY BIT(1)  
#define IIR_INT_RECEIVED_DATA BIT(2)  

// PROTOCOL
#define SP_SYNC_BYTE 0xFA  
#define SP_OP_MOUSE_MOVE 0x01
#define SP_OP_FIRE 0x02
#define SP_OP_SEED 0x03
#define SP_OP_READY 0x04  
#define SP_OP_DISCONNECT 0x05  

#define SP_BUF_SIZE 256

typedef struct {
    int hook_id;
    uint8_t buffer[SP_BUF_SIZE];
    int head;
    int tail;
} SerialPortData;

SerialPortData* (get_sp_data)();

void sp_push_byte(uint8_t byte);
int sp_pop_byte(uint8_t *byte);

int (get_lcr)(uint8_t *lcr);
int (set_bit_rate)(int bit_rate);
int (setup_lcr)(int len, int stop);
int (get_ier)(uint8_t *p);
int (ier_enable_receive)();
int (sp_subscribe_int)(uint8_t *bit_no);
int (set_fcr)(uint8_t fcr);
int (fifo_en)();
int (get_lsr)(uint8_t *lsr);
int (send_char)(uint8_t char_send);
int (read_char)(uint8_t *char_rec);
int (sp_unsubscribe_int)();
int (ier_enable_transmit)();
void (sp_ih)();

int (setup_sp)();

#endif
