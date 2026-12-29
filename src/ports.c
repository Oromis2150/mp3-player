/* GPIO setup for the 5 V / 16 MHz ATmega328P Pro Mini. */
#include "ports.h"

static void Init_PortB(void)
{
    PORTB &= (uint8_t)~LED_MASK;   /* Load the off level before enabling outputs. */
    DDRB  |= LED_MASK;             /* PB0 and PB1 drive the external LEDs. */
}

static void Init_PortC(void)
{
    DDRC  &= (uint8_t)~(OLED_SDA | OLED_SCL);  /* Release both TWI lines. */
    PORTC &= (uint8_t)~(OLED_SDA | OLED_SCL);  /* Use external bus pull-ups. */
}

static void Init_PortD(void)
{
    DDRD  &= (uint8_t)~(BUTTON_MASK | PLAYER_BUSY);
    PORTD |= BUTTON_MASK;            /* Internal pull-ups: pressed reads zero. */
    PORTD &= (uint8_t)~PLAYER_BUSY;  /* DFPlayer drives this input. */
}

void Init_Ports(void)
{
    Init_PortB();
    Init_PortC();
    Init_PortD();
}
