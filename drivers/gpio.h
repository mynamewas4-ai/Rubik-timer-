#ifndef GPIO_H_
#define GPIO_H_

#include <stdint.h>
#include "defines.h"

//	pins mapping 
typedef enum
{
	IO_FSM_RT_WAITLED      = pb0,
	IO_SHIFTREG_CODE_LATCH = pb1,
	IO_SHIFTREG_POS_LATCH  = pb2,
	IO_SPI_MOSI            = pb3,
	IO_SPI_MISO            = pb4,
	IO_SPI_SCK             = pb5,
	IO_XTAL1               = pb6,
	IO_XTAL2               = pb7,
	
	IO_FSM_RT_LEFT         = pc0,
	IO_FSM_RT_RIGHT        = pc1,
	IO_FSM_RT_RESET        = pc2,
	IO_UNUSED1             = pc3,
	IO_I2C_SDA             = pc4,
	IO_I2C_SCL             = pc5,
	IO_SYSTEM_RESET        = pc6,
	
	IO_UART_RX             = pd0,
	IO_UART_TX             = pd1,
	IO_UNUSED2             = pd2,
	IO_UNUSED3             = pd3,
	IO_UNUSED4             = pd4,
	IO_FSM_RESULT_LOG  = pd5,
	IO_FSM_RESULT_SAVE      = pd6,
	IO_FSM_RT_READY_LED    = pd7
} io_e;

/* input or output */
typedef enum
{
	IO_INPUT = 0,
	IO_OUTPUT = 1
} io_direc_e;

typedef enum
{
	IO_PULLUP = 1,
	IO_FLOAT = 0
}io_pullup_e;

/* logic state */
typedef enum
{
	IO_LOW = 0,
	IO_HIGH = 1
} io_state_e;

typedef enum
{
	IO_TRIGGER_RISING,
	IO_TRIGGER_FALLING,
	IO_TRIGGER_NONE
}io_trigger_e;

/* --- function prototype --- */
void io_set_dir(io_e pin, io_direc_e dir);
void io_pullup(io_e pin, io_pullup_e pullup);
void io_write(io_e pin, io_state_e state);
void io_toggle(io_e pin);
io_state_e io_read(io_e pin);
io_trigger_e io_check_trigger(io_e pin);
void gpio_normal_init(void);

#endif /* GPIO_H_ */
