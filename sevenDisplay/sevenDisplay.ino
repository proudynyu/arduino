#define F_CPU 16000000

#include <avr/io.h>
#include <util/delay.h>
#include <avr/pgmspace.h>

#define DISPLAY PORTD

const unsigned char tabela[] PROGMEM = {
  0xc0, 0xf9, 0xa4, 0xb0, 0x99, 0x92, 0x82, 0xf8,
  0x80, 0x98, 0x88, 0x83, 0xc6, 0xa1, 0x86, 0x8e};

int main(void) {
  DDRD = 0xFF;
  PORTD = 0xFF;
  UCSR0B =   0X00;
  
  for (unsigned char i = 0;;) {
    i = i == 15 ? 0 : (i+1);
    
    DISPLAY = pgm_read_byte(&tabela[i]);
    
    _delay_ms(1000);
  }
}
