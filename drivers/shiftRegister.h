#ifndef SHIFTREGISTER_H_
#define SHIFTREGISTER_H_

#include "spi.h"
#include <avr/pgmspace.h>

void send_code(uint8_t num);
void send_pos(uint8_t digit);
void clear(void);


#endif /* SHIFTREGISTER_H_ */