/**
 * @file serial_port.h
 * @brief Serial port hardware configuration, interrupts, and protocol definitions.
 */

#ifndef _SERIAL_PORT_H_
#define _SERIAL_PORT_H_

#include <lcom/lcf.h>

/** @name Serial Port Hardware Constants */
/**@{*/
#define COM1_IRQ 4                 /**< @brief COM1 IRQ line */
#define COM1_ADDR 0x3F8            /**< @brief COM1 base I/O address */
#define FIXED_FREQ 115200          /**< @brief UART internal base frequency */
#define SP_DEFAULT_WORD_LEN  8     /**< @brief Default configuration: 8 bits per word */
#define SP_DEFAULT_STOP_BITS 1     /**< @brief Default configuration: 1 stop bit */
#define SP_DEFAULT_BIT_RATE 115200 /**< @brief Default configuration: 115200 bps */
/**@}*/

/** @name Serial Port Register Offsets */
/**@{*/
#define SP_RBR 0 /**< @brief Receiver Buffer Register (Read) */
#define SP_THR 0 /**< @brief Transmitter Holding Register (Write) */
#define SP_DLL 0 /**< @brief Divisor Latch LSB (DLAB=1) */
#define SP_DLM 1 /**< @brief Divisor Latch MSB (DLAB=1) */
#define SP_IER 1 /**< @brief Interrupt Enable Register (DLAB=0) */
#define SP_IIR 2 /**< @brief Interrupt Identification Register (Read) */
#define SP_FCR 2 /**< @brief FIFO Control Register (Write) */
#define SP_LCR 3 /**< @brief Line Control Register */
#define SP_LSR 5 /**< @brief Line Status Register */
/**@}*/

/** @name LCR (Line Control Register) Bits */
/**@{*/
#define LCR_WORD_LEN_5 0x00               /**< @brief 5 bits per word */
#define LCR_WORD_LEN_6 BIT(0)             /**< @brief 6 bits per word */
#define LCR_WORD_LEN_7 BIT(1)             /**< @brief 7 bits per word */
#define LCR_WORD_LEN_8 (BIT(0) | BIT(1))  /**< @brief 8 bits per word */
#define LCR_STOP_2 BIT(2)                 /**< @brief 2 stop bits */
#define LCR_PARITY_EVEN (BIT(3) | BIT(4)) /**< @brief Even parity */
#define LCR_DLAB BIT(7)                   /**< @brief Divisor Latch Access Bit */
/**@}*/

/** @name IER (Interrupt Enable Register) Bits */
/**@{*/
#define IER_ENREC_INT BIT(0)       /**< @brief Enable Received Data Available Interrupt */
#define IER_ENTX_INT BIT(1)        /**< @brief Enable Transmitter Holding Register Empty Interrupt */
#define IER_CLEAR_INT_MASK 0xF8    /**< @brief Mask to clear basic interrupts */
/**@}*/

/** @name FCR (FIFO Control Register) Bit */
/**@{*/
#define FCR_EN_1 BIT(0) /**< @brief Enable both FIFOs */
/**@}*/

/** @name LSR (Line Status Register) Bits */
/**@{*/
#define LSR_DATA_READY BIT(0) /**< @brief Receiver Data Ready */
#define LSR_THR BIT(5)        /**< @brief Transmitter Holding Register Empty */
/**@}*/

/** @name IIR (Interrupt Identification Register) Bits */
/**@{*/
#define IIR_INT_NOT_PENDING BIT(0)        /**< @brief Interrupt Not Pending Flag */
#define IIR_INT_ID_MASK (BIT(1) | BIT(2) | BIT(3)) /**< @brief Mask to identify interrupt origin */
#define IIR_INT_THR_EMPTY BIT(1)          /**< @brief THR Empty Interrupt */
#define IIR_INT_RECEIVED_DATA BIT(2)      /**< @brief Received Data Available Interrupt */
/**@}*/

/** @name Application Communication Protocol Opcodes */
/**@{*/
#define SP_SYNC_BYTE 0xFA         /**< @brief Synchronization byte to start a packet */
#define SP_OP_MOUSE_MOVE 0x01     /**< @brief Opcode: Opponent mouse moved */
#define SP_OP_FIRE 0x02           /**< @brief Opcode: Opponent fired cannon */
#define SP_OP_SEED 0x03           /**< @brief Opcode: Share random seed */
#define SP_OP_READY 0x04          /**< @brief Opcode: Opponent is ready in lobby */
#define SP_OP_DISCONNECT 0x05     /**< @brief Opcode: Opponent left the lobby/game */
/**@}*/

#define SP_BUF_SIZE 256 /**< @brief Size of the circular buffer for incoming serial data */

/**
 * @brief Struct representing the circular buffer and hook ID for the serial port.
 */
typedef struct {
    int hook_id;                 /**< @brief IRQ hook ID for sys_irqsetpolicy */
    uint8_t buffer[SP_BUF_SIZE]; /**< @brief Circular buffer for incoming bytes */
    int head;                    /**< @brief Index to read the next byte from */
    int tail;                    /**< @brief Index to write the next byte to */
} SerialPortData;

/**
 * @brief Retrieves the serial port data structure (circular buffer).
 * @return Pointer to the SerialPortData structure.
 */
SerialPortData* (get_sp_data)();

/**
 * @brief Pushes a received byte into the circular buffer.
 * @param byte The byte to be inserted.
 */
void sp_push_byte(uint8_t byte);

/**
 * @brief Pops a byte from the circular buffer.
 * @param byte Address to store the popped byte.
 * @return 0 on success, 1 if the buffer is empty.
 */
int sp_pop_byte(uint8_t *byte);

/**
 * @brief Reads the Line Control Register (LCR).
 * @param lcr Address to store the LCR value.
 * @return 0 on success, non-zero otherwise.
 */
int (get_lcr)(uint8_t *lcr);

/**
 * @brief Sets the bit rate (baud rate) for serial communication.
 * @param bit_rate The target bit rate (e.g., 115200).
 * @return 0 on success, non-zero otherwise.
 */
int (set_bit_rate)(int bit_rate);

/**
 * @brief Configures the Line Control Register (word length and stop bits).
 * @param len Bits per word (5 to 8).
 * @param stop Number of stop bits (1 or 2).
 * @return 0 on success, non-zero otherwise.
 */
int (setup_lcr)(int len, int stop);

/**
 * @brief Reads the Interrupt Enable Register (IER).
 * @param p Address to store the IER value.
 * @return 0 on success, non-zero otherwise.
 */
int (get_ier)(uint8_t *p);

/**
 * @brief Enables interrupts for received data available.
 * @return 0 on success, non-zero otherwise.
 */
int (ier_enable_receive)();

/**
 * @brief Subscribes to serial port interrupts.
 * @param bit_no Address to store the assigned IRQ bit mask.
 * @return 0 on success, non-zero otherwise.
 */
int (sp_subscribe_int)(uint8_t *bit_no);

/**
 * @brief Configures the FIFO Control Register (FCR).
 * @param fcr The configuration value to write.
 * @return 0 on success, non-zero otherwise.
 */
int (set_fcr)(uint8_t fcr);

/**
 * @brief Enables the UART FIFOs.
 * @return 0 on success, non-zero otherwise.
 */
int (fifo_en)();

/**
 * @brief Reads the Line Status Register (LSR).
 * @param lsr Address to store the LSR value.
 * @return 0 on success, non-zero otherwise.
 */
int (get_lsr)(uint8_t *lsr);

/**
 * @brief Sends a single byte over the serial port (polling).
 * @param char_send The byte to transmit.
 * @return 0 on success, non-zero otherwise.
 */
int (send_char)(uint8_t char_send);

/**
 * @brief Reads a single byte from the serial port (polling).
 * @param char_rec Address to store the received byte.
 * @return 0 on success, 1 if no data is available.
 */
int (read_char)(uint8_t *char_rec);

/**
 * @brief Unsubscribes from serial port interrupts and disables FIFOs/interrupts.
 * @return 0 on success, non-zero otherwise.
 */
int (sp_unsubscribe_int)();

/**
 * @brief Enables interrupts for transmitter holding register empty.
 * @return 0 on success, non-zero otherwise.
 */
int (ier_enable_transmit)();

/**
 * @brief Serial Port Interrupt Handler (IH).
 * * Reads all available bytes from the Receiver Buffer and pushes them to the circular buffer.
 */
void (sp_ih)();

/**
 * @brief Fully initializes the serial port (bit rate, LCR, IER, and subscriptions).
 * @return 0 on success, non-zero otherwise.
 */
int (setup_sp)();

#endif /* _SERIAL_PORT_H_ */
