#include "ticktime.h"

// KH?I T?O
volatile time_t   time_counters = {0, 0, 0};
volatile uint8_t  BCD[7]        = {0};
volatile uint8_t  digit_index   = 0;

void update_time(void)
{
	if (++time_counters.subsecs >= 1000) {
		time_counters.subsecs = 0;
		if (++time_counters.secs >= 60) {
			time_counters.secs = 0;
			if (++time_counters.mins >= 60) {
				time_counters.mins = 0;
			}
		}
	}
	convert_BCD();
}

void stop_update(void)
{
	timer0_ISRcomA_disable();
}

void start_update(void)
{
	timer0_ISRcomA_enable();
}

void convert_BCD(void)
{
	uint16_t s  = time_counters.subsecs;
	uint8_t sec = time_counters.secs;
	uint8_t min = time_counters.mins;

	BCD[0] = s % 10;
	BCD[1] = (s / 10)  % 10;
	BCD[2] = (s / 100) % 10;
	BCD[3] = sec % 10;
	BCD[4] = sec / 10;
	BCD[5] = min % 10;
	BCD[6] = min / 10;
}
