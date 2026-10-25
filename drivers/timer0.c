#include "timer0.h"

void timer0_init(void)
{
	OCR0A = 249;       // 1ms @16MHz/64
	OCR0B = 12;
	TCCR0A = (1<<WGM01);
	TCCR0B = (1<<CS01)|(1<<CS00);
}

inline void timer0_ISRcomA_disable()
{
	TIMSK0 &= ~(1<<OCIE0A);
}

inline void timer0_ISRcomA_enable()
{
	TIMSK0 |= 1<<OCIE0A;
}

inline void timer0_ISRcomB_disable()
{
	TIMSK0 &= ~(1<<OCIE0B);
}

inline void timer0_ISRcomB_enable()
{
	TIMSK0 |= 1<<OCIE0B;
}

