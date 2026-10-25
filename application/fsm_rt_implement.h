#ifndef FSM_RT_IMPLEMENT_H_
#define FSM_RT_IMPLEMENT_H_

#include "fsm_rt_input.h"
#include "ticktime.h"
#include "display.h"

extern unsigned int wait_counter;
extern unsigned int led_counter;

typedef enum
{
	IDLE,
	WAIT,
	READY,
	TIMING,
	STOP
}rubiktimerfsm_state_t;

// function prototype
void rubiktimerfsm_update(void);


#endif /* FSM_RT_IMPLEMENT_H_ */