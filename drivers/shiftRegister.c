#include "shiftRegister.h"


const uint8_t Tab_7SA[10] PROGMEM =
{
	0xC0,0xF9,0xA4,0xB0,0x99,
	0x92,0x82,0xF8,0x80,0x90
};

inline void  send_code(uint8_t num)
{
	spi_master_transmit(pgm_read_byte(&Tab_7SA[num]));
	io_write(IO_SHIFTREG_CODE_LATCH,IO_HIGH);
	io_write(IO_SHIFTREG_CODE_LATCH,IO_LOW);
}

inline void  send_pos(uint8_t digit)
{
	spi_master_transmit(1<<digit);
	io_write(IO_SHIFTREG_POS_LATCH,IO_HIGH);
	io_write(IO_SHIFTREG_POS_LATCH,IO_LOW);
}

inline void  clear(void)
{
	spi_master_transmit(0x00);		
	io_write(IO_SHIFTREG_POS_LATCH,IO_HIGH);
	io_write(IO_SHIFTREG_POS_LATCH,IO_LOW);
	
	spi_master_transmit(0xff);		
	io_write(IO_SHIFTREG_CODE_LATCH,IO_HIGH);
	io_write(IO_SHIFTREG_CODE_LATCH,IO_LOW);
}
