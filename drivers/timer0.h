#ifndef TIMER0_H_
#define TIMER0_H_

#include <avr/io.h>

void timer0_init(void);
void timer0_ISRcomA_disable(void);
void timer0_ISRcomA_enable(void);
void timer0_ISRcomB_disable(void);
void timer0_ISRcomB_enable(void);

#endif /* TIMER0_H_ */