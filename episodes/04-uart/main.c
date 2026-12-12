/*
  ATmega32 from Zero - Episode 4: UART: Talk to Your Computer
  Interface: USART (PD0 RXD, PD1 TXD)
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - Adapter TX -> PD0 (RXD), adapter RX -> PD1 (TXD), adapter GND -> GND
    - LED: PB0 via 220 ohm
    - Open a serial terminal at 9600 baud
*/

// Send and receive text over the USART at 9600 baud.
#include <avr/io.h>

static void uart_putc(char c) {
    while (!(UCSRA & (1 << UDRE)));      // wait for an empty buffer
    UDR = c;
}

static void uart_puts(const char *s) {
    while (*s) uart_putc(*s++);
}

int main(void) {
    UBRRL = 103;                         // 9600 baud at 16 MHz
    UCSRB = (1 << RXEN) | (1 << TXEN);   // receiver and transmitter on
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);  // 8N1
    DDRB |= (1 << PB0);

    uart_puts("Hello from ATmega32! Send 1 or 0\r\n");
    while (1) {
        if (UCSRA & (1 << RXC)) {            // a character arrived
            char c = UDR;
            if (c == '1') { PORTB |= (1 << PB0); uart_puts("LED on\r\n"); }
            if (c == '0') { PORTB &= ~(1 << PB0); uart_puts("LED off\r\n"); }
        }
    }
}
