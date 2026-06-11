#define F_CPU 16000000

#include <avr/io.h>
#include <avr/pgmspace.h>
#include <util/delay.h>

#define set_bit(y, bit_x) (y |= (1<<bit_x))
#define clr_bit(y, bit_x) (y &= ~(1<<bit_x))

#define pulso_enable() _delay_ms(1); set_bit(CONTR_LCD, E); _delay_ms(1); clr_bit(CONTR_LCD, E); _delay_ms(45)

#define DADOS_LCD PORTD
#define CONTR_LCD PORTB
#define RS PB1
#define E PB0

const unsigned char msg1[] PROGMEM = " UNIFAAT";
const unsigned char msg2[] PROGMEM = "ENG. ELETRICA";

void cmd_LCD(unsigned char c, char cd);
void escreve_LCD(char *c);
void init_LCD();

int main(void){
  DDRB = 0xFF;
  DDRD = 0xFF;
  UCSR0B = 0x00;

  init_LCD();

  for(unsigned char i = 0; i < 8; i++)
    cmd_LCD(pgm_read_byte(&msg1[i]), 1);

  cmd_LCD(0xC0, 0);

  for(unsigned char i = 0; i < 13; i++)
    cmd_LCD(pgm_read_byte(&msg2[i]), 1);

  for(;;);
}

void cmd_LCD(unsigned char c, char cd){
  DADOS_LCD = c;

  if (cd == 0) clr_bit(CONTR_LCD, RS);
  else         set_bit(CONTR_LCD, RS);

  pulso_enable();

  if (cd == 0 && c < 4) _delay_ms(2);
}

void escreve_LCD(char *c){
  for(; *c != 0; c++) cmd_LCD(*c, 1);
}

void init_LCD(){
  clr_bit(CONTR_LCD, RS);

  _delay_ms(15);

  DADOS_LCD = 0x38;

  pulso_enable();
  _delay_ms(5);
  pulso_enable();
  _delay_ms(200);
  pulso_enable();
  pulso_enable();

  cmd_LCD(0x08, 0); // off
  cmd_LCD(0x01, 0); // clear
  cmd_LCD(0x0C, 0); // on
  cmd_LCD(0x80, 0); // cursor init
}
