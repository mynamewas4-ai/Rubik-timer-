#ifndef FSM_RT_INPUT_H_
#define FSM_RT_INPUT_H_
#include "gpio.h"

typedef enum
{
	hand_none,
	hand_one,
	hand_both
} rubiktimerfsm_in_hand_t;

typedef enum
{
	reset_pressed,
	reset_release
}rubiktimerfsm_in_reset_t;

rubiktimerfsm_in_hand_t check_hands(void);
rubiktimerfsm_in_reset_t check_resetbutton(void);

#endif /* FSM_RT_INPUT_H_ */