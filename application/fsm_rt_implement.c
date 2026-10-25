#include "fsm_rt_implement.h"

static rubiktimerfsm_state_t rubiktimer_state = IDLE;
unsigned int wait_counter = 0;
unsigned int led_counter = 0;

void rubiktimerfsm_update(void)
{
	switch (rubiktimer_state)
	{
		case IDLE:
		{
			if (check_hands() == hand_both)
			{
				rubiktimer_state = WAIT;
				wait_counter = 100;
				io_write(IO_FSM_RT_WAITLED,IO_HIGH);
			}
			break;
		}
		
		case WAIT:
		{	
			if ((check_hands()== hand_none) || (check_hands() == hand_one))
			{
				rubiktimer_state = IDLE;
				io_write(IO_FSM_RT_WAITLED,IO_LOW);
				wait_counter	= 0;
			}
			
			else if (wait_counter == 0)
			{
				rubiktimer_state = READY;
				io_write(IO_FSM_RT_WAITLED,IO_LOW);
				io_write(IO_FSM_RT_READY_LED,IO_HIGH);
				start_display();
			}
			break;
		}
		
		case READY:
		{
			if ((check_hands() == hand_none) || (check_hands() == hand_one))
			{
				rubiktimer_state = TIMING;
				io_write(IO_FSM_RT_READY_LED,IO_LOW);
				start_update();
			}
			break;
		}
		
		case TIMING:
		{
			if (led_counter == 0)
			{
				io_toggle(IO_FSM_RT_READY_LED);
				io_toggle(IO_FSM_RT_WAITLED);
				led_counter = 4;	
			}
			
			if(check_hands() == hand_both)
			{
				rubiktimer_state = STOP;
				stop_update();
				io_write(IO_FSM_RT_WAITLED,IO_LOW);
				io_write(IO_FSM_RT_READY_LED,IO_LOW);
			}
			break;
		}
		
		case STOP:
		{
			if(check_resetbutton() == reset_pressed)
			{
				rubiktimer_state = IDLE;
				stop_display();
				time_counters.subsecs = 0;
				time_counters.secs    = 0;
				time_counters.mins    = 0;

				BCD[0] = 0;
				BCD[1] = 0;
				BCD[2] = 0;
				BCD[3] = 0;
				BCD[4] = 0;
				BCD[5] = 0;
				BCD[6] = 0;
				digit_index = 0;
				clear();
			}
			break;
		}
	}
};