#include "init.h"
#include "fsm_rt_implement.h"

int main(void)
{	
	init();
	while (1)
	{
		{
			rubiktimerfsm_update();
		}
	}
}

ISR(TIMER0_COMPA_vect)
{
	update_time();
	convert_BCD();
}

ISR(TIMER0_COMPB_vect)
{
	refresh();
	OCR0B = (OCR0B < 236)? OCR0B + 32 : 12;
}

ISR(TIMER1_COMPA_vect)
{
	if (wait_counter) wait_counter--;
	if (led_counter) led_counter--;
}