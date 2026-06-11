#define F_CPU 16000000

#include <avr/io.h>
#include <avr/pgmspace.h>
#include <util/delay.h>

#define set_bit(y, bit_x) (y |= (1<<bit_x))
#define clr_bit(y, bit_x) (y &= ~(1<<bit_x))
#define cpl_bit(y, bit_x) (y ^= (1<<bit_x))
#define tst_bit(y, bit_x) (y & (1<<bit_x))

#define pulso_enable() _delay_ms(1); set_bit(CONTR_LCD, E); _delay_ms(1); clr_bit(CONTR_LCD, E); _delay_ms(45)

#define DADOS_LCD PORTD
#define CONTR_LCD PORTB
#define RS        PB1
#define E         PB0
#define BACK      PB2

#define nibble_dados 1

const unsigned char msg1[] PROGMEM = "UNIFAAT 2020";
const unsigned char msg2[] PROGMEM = "9s ENG. ELETRICA";

void cmd_LCD(unsigned char c, char cd);
void escreve_LCD(char *c);
void init_LCD();
void escreve_flash(const char *c);

int main(void){
  DDRB = 0xFF;
  DDRD = 0xFF;

  init_LCD();
  
  escreve_flash(msg1);

  cmd_LCD(0xC0, 0);

  escreve_flash(msg2);

  while(1){}
}

void cmd_LCD(unsigned char c, char cd){

  if (cd == 0) clr_bit(CONTR_LCD, RS);
  else         set_bit(CONTR_LCD, RS);

  #if (nibble_dados)
    DADOS_LCD = (DADOS_LCD & 0x0F) | (0xF0 & c);
  #else
    DADOS_LCD = (DADOS_LCD & 0xF0) | (c >> 4);
  #endif

  pulso_enable();

  #if (nibble_dados)
    DADOS_LCD = (DADOS_LCD & 0x0F) | (0xF0 & (c <<4));
  #else
    DADOS_LCD = (DADOS_LCD & 0xF0) | (0x0F & c);
  #endif

  pulso_enable();

  if (cd == 0 && c < 4) _delay_ms(2);
}

void escreve_LCD(char *c){
  for(; *c != 0; c++) cmd_LCD(*c, 1);
}

void init_LCD(){
  clr_bit(CONTR_LCD, RS);
  clr_bit(CONTR_LCD, E);

  _delay_ms(20);

  #if (nibble_dados)
    DADOS_LCD = (DADOS_LCD & 0x0F) | 0x30;
  #else
    DADOS_LCD = (DADOS_LCD & 0xF0) | 0x03;
  #endif

  pulso_enable();
  _delay_ms(5);
  pulso_enable();
  _delay_ms(200);
  pulso_enable();

  #if (nibble_dados)
    DADOS_LCD = (DADOS_LCD & 0x0F) | 0x20;
  #else
    DADOS_LCD = (DADOS_LCD & 0xF0) | 0x02;
  #endif

  pulso_enable();

  cmd_LCD(0x28, 0);

  cmd_LCD(0x08, 0); // off
  cmd_LCD(0x01, 0); // clear
  cmd_LCD(0x0C, 0); // on
  cmd_LCD(0x80, 0); // cursor init
}

void escreve_flash(const char *c){
  for (; pgm_read_byte(&(*c)) != 0; c++)  cmd_LCD(pgm_read_byte(&(*c)), 1);
}
