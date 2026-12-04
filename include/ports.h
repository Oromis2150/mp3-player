#ifndef PORTS_H
#define PORTS_H

#define TRUE    (0x01)
#define FALSE   (0x00)

void Init_Ports(void);
void Init_PortB(void);

#define DDRB    (*((volatile unsigned char *) 0x24)) // Direction (1 = OUT, 0 = IN)
#define PINB    (*((volatile unsigned char *) 0x23)) // Input Pins (READ)
#define PORTB   (*((volatile unsigned char *) 0x25)) // Output/Pull-Up (WRITE)

#define TEST_RED_LED        (0x01) // B.0 TEST LED
#define TEST_GRN_LED        (0x02) // B.1 TEST LED
#define TEST_BLU_LED        (0x04) // B.2 TEST LED

#endif /* PORTS_H */
