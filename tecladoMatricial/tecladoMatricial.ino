#include "def_functions.h"

const unsigned char msg[] = "DADOS 4BIT";
const unsigned char msg2[] = "INTERFACE DE";

int main(void) {
    DDRD = 0xFF;
    DDRB = 0xFF;
    UCSR0B = 0xFF;

    init4bit();

    for(;;){};
}
