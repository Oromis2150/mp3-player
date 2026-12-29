/* Standalone GPIO bring-up. Build with optimization for avr-libc delays. */
#include "ports.h"
#include <util/delay.h>

int main(void)
{
    Init_Ports();

    for (;;) {
        PORTB &= (uint8_t)~GRN_LED;
        PORTB |= RED_LED;
        _delay_ms(500);

        PORTB &= (uint8_t)~RED_LED;
        PORTB |= GRN_LED;
        _delay_ms(500);
    }
}
