#include "timer1.h"
void timer1_init(void)
{
	OCR1A = 1249;
	TCCR1A = 0X00;
	TCCR1B = (1<<WGM12)|(1<<CS11)|(1<<CS10);
	TIMSK1 = (1<<OCIE1A);
}