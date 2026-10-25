#include "fsm_rt_input.h"

rubiktimerfsm_in_hand_t check_hands()
{
	if ((io_read(IO_FSM_RT_LEFT)==IO_HIGH) && (io_read(IO_FSM_RT_RIGHT)==IO_HIGH)) return hand_both;
	else if ((io_read(IO_FSM_RT_LEFT)==IO_LOW) && (io_read(IO_FSM_RT_RIGHT)==IO_LOW)) return hand_none;
	else return hand_one;
}
rubiktimerfsm_in_reset_t check_resetbutton()
{
	return (io_read(IO_FSM_RT_RESET) ==  IO_HIGH)?reset_pressed:reset_release;
}
