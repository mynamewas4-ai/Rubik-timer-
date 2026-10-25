#include "init.h"

void init(void)
{
	gpio_normal_init();
	spi_master_init();
	timer0_init();
	timer1_init();
	clear();
	sei();
}