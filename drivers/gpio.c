#include "gpio.h"

	static io_state_e old_state[23];

void io_set_dir(io_e pin, io_direc_e dir)
{
	volatile uint8_t *ddr = IO_DDR(pin);
	uint8_t bit = get_bit(pin);
	if (dir == IO_OUTPUT)
	*ddr |= (1 << bit);
	else
	*ddr &= ~(1 << bit);
}

void io_pullup(io_e pin, io_pullup_e pullup)
{
	volatile uint8_t *port = IO_PORT(pin);
	uint8_t bit = get_bit(pin);
	
	if (pullup == IO_PULLUP)
	*port |= (1<<bit);
	else
	*port &= ~(1<<bit);
}

void io_write(io_e pin, io_state_e state)
{
	volatile uint8_t *port = IO_PORT(pin);
	uint8_t bit = get_bit(pin);
	
	if (state == IO_HIGH)
	*port |= (1 << bit);
	else
	*port &= ~(1 << bit);
}

void io_toggle(io_e pin)
{
	volatile uint8_t *port = IO_PORT(pin);
	uint8_t bit = get_bit(pin);
	*port ^= (1 << bit);
}

io_state_e io_read(io_e pin)
{
	volatile uint8_t *pinreg = IO_PINREG(pin);
	uint8_t bit = get_bit(pin);
	return ((*pinreg & (1 << bit)) ? IO_HIGH : IO_LOW);
}

io_trigger_e io_check_trigger(io_e pin)
{
	io_state_e current_state = io_read(pin);
	if ((old_state[pin] == IO_LOW) && (current_state ==  IO_HIGH))
	{
		old_state[pin] = current_state;
		return IO_TRIGGER_RISING;
	}
	else if ((old_state[pin] == IO_HIGH) && (current_state == IO_LOW))
	{
		old_state[pin] = current_state;
		return IO_TRIGGER_FALLING;
	}
	else
	{
		old_state[pin] = current_state;
		return IO_TRIGGER_NONE;
	}
}

void gpio_normal_init(void)
{
		io_set_dir(IO_SHIFTREG_CODE_LATCH,IO_OUTPUT);
		io_set_dir(IO_SHIFTREG_POS_LATCH,IO_OUTPUT);
		
		io_set_dir(IO_FSM_RT_WAITLED,IO_OUTPUT);
		io_set_dir(IO_FSM_RT_READY_LED,IO_OUTPUT);
		io_set_dir(IO_FSM_RT_LEFT,IO_INPUT);
		io_set_dir(IO_FSM_RT_RIGHT,IO_INPUT);
		io_set_dir(IO_FSM_RT_RESET,IO_INPUT);
		
		io_set_dir(IO_FSM_RESULT_SAVE,IO_INPUT);
		io_set_dir(IO_FSM_RESULT_LOG,IO_INPUT);
		
		for (int i=0;i<23;i++)
		{
			old_state[i] = io_read(i);
		}
}