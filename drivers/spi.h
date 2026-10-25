#ifndef SPI_H_
#define SPI_H_

#include "gpio.h"

void spi_master_init(void);
void spi_master_transmit(uint8_t data);

#endif /* SPI_H_ */