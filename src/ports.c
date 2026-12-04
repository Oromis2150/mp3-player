#include "ports.h"

void Init_Ports(void) {
    Init_PortB();
}
void Init_PortB(void) {
    PORTB = 0x00;       // Port B Set LOW
    DDRB  = 0x00;       // Input Initially

    PORTB   |= TEST_RED_LED; // TEST_RED_LED set HIGH
    DDRB    |= TEST_RED_LED; // Pin Direction OUT
}