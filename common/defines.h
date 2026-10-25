#ifndef DEFINES_H_
#define DEFINES_H_

#include <avr/io.h>

#define pb0  0
#define pb1  1
#define pb2  2
#define pb3  3
#define pb4  4
#define pb5  5
#define pb6  6
#define pb7  7

#define pc0  8
#define pc1  9
#define pc2 10
#define pc3 11
#define pc4 12
#define pc5 13
#define pc6 14

#define pd0 15
#define pd1 16
#define pd2 17
#define pd3 18
#define pd4 19
#define pd5 20
#define pd6 21
#define pd7 22

#define IO_PORT(pin)   ( ((pin) >= pd0) ? &PORTD : ((pin) >= pc0) ? &PORTC : &PORTB )
#define IO_DDR(pin)    ( ((pin) >= pd0) ? &DDRD  : ((pin) >= pc0) ? &DDRC  : &DDRB )
#define IO_PINREG(pin) ( ((pin) >= pd0) ? &PIND  : ((pin) >= pc0) ? &PINC  : &PINB )

#define get_bit(pin) ( ((pin) >= pd0) ? ((pin) - 15) & 0x07 : ((pin) >= pc0) ? ((pin) - 8) & 0x07 : (pin) & 0x07 )




#endif /* DEFINES_H_ */