#ifndef PORTS_H
#define PORTS_H

#include <avr/io.h>

/* Port B masks             Pro Mini header / function */
#define RED_LED      _BV(PB0)   /* D8  external red LED, active high */
#define GRN_LED      _BV(PB1)   /* D9  external green LED, active high */
#define LED_MASK     (RED_LED | GRN_LED)

/* Port C masks */
#define OLED_SDA     _BV(PC4)   /* A4  TWI data */
#define OLED_SCL     _BV(PC5)   /* A5  TWI clock */

/* Port D masks. RX and TX are named from the ATmega's perspective. */
#define UART_RX      _BV(PD0)   /* D0  FTDI TX or DFPlayer TX */
#define UART_TX      _BV(PD1)   /* D1  FTDI RX or DFPlayer RX */
#define BTN_PREV     _BV(PD2)   /* D2  previous, switch to GND */
#define BTN_SELECT   _BV(PD3)   /* D3  select or play/pause, switch to GND */
#define BTN_NEXT     _BV(PD4)   /* D4  next, switch to GND */
#define PLAYER_BUSY  _BV(PD5)   /* D5  low during playback */
#define BUTTON_MASK  (BTN_PREV | BTN_SELECT | BTN_NEXT)

void Init_Ports(void);

#endif
