#ifndef TICKTIME_H_
#define TICKTIME_H_

#include <stdint.h>
#include "timer0.h"

typedef struct {
	uint16_t subsecs;
	uint8_t  secs;
	uint8_t  mins;
} time_t;                          

extern volatile time_t   time_counters;
extern volatile uint8_t  BCD[7];
extern volatile uint8_t  digit_index;

void update_time(void);
void convert_BCD(void);
void stop_update(void);
void start_update(void);

#endif /* TICKTIME_H_ */
