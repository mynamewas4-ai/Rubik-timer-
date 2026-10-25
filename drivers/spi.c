#include "spi.h"

void spi_master_init()	
{
	io_set_dir(IO_SPI_MOSI,IO_OUTPUT);
	io_set_dir(IO_SPI_SCK,IO_OUTPUT);
	SPCR = (1<<SPE)|(1<<MSTR)|(1<<DORD);   // Enable, Master, LSB first
	SPSR = (1<<SPI2X);                     // f_OSC/2
}

inline void spi_master_transmit(uint8_t data)
{
	SPDR = data;
	while(!(SPSR & (1<<SPIF)));
}