#define F_CPU

#include <avr/io.h>
#include <util/delay.h>

#define set_bit(y, bit_x) (y |= (1 << bit_x))
#define cpl_bit(y, bit_x) (y ^= (1 << bit_x))
#define tst_bit(y, bit_x) (y & (1 << bit_x))
#define clr_bit(y, bit_x) (y &= ~(1 << bit_x))

#define BUTTON PB2
#define LED PD7

int main(void) {
  set_bit(DDRD, LED);

  clr_bit(DDRB, BUTTON);
  set_bit(PORTB, BUTTON);

  while(1){
    if (!tst_bit(PINB, BUTTON)){
      while(!tst_bit(PINB, BUTTON));

      _delay_ms(10);

      cpl_bit(PORTD, LED);
    }
  }
}
