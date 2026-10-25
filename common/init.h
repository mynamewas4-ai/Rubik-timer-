#ifndef INIT_H_
#define INIT_H_

#include "gpio.h"
#include "spi.h"
#include "timer0.h"
#include "timer1.h"
#include "shiftRegister.h"
#include <avr/interrupt.h>

void init(void);

#endif /* INIT_H_ */