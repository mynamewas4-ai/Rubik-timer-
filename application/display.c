	#include "display.h"

	inline void refresh()
	{
		clear();
		send_code(BCD[digit_index]);
		send_pos(digit_index);
		digit_index = (digit_index < 6) ? digit_index + 1 : 0;
	}

	inline void stop_display()
	{
		timer0_ISRcomB_disable();
	}

	inline void start_display()
	{
		timer0_ISRcomB_enable();
	}