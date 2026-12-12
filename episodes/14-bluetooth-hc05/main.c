/*
  ATmega32 from Zero - Episode 14: Bluetooth Control from Your Phone (HC-05)
  Interface: USART
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - HC-05 VCC -> 5V, GND -> GND
    - HC-05 TXD -> PD0 (RXD)
    - PD1 (TXD) -> 1k -> HC-05 RXD, with 2k from HC-05 RXD to GND (divides 5V to about 3.3V)
    - LED: PB0 via 220 ohm
    - Disconnect the USB serial adapter: the HC-05 uses the USART now
*/

// Send 1 or 0 from your phone to switch the LED.
#include <avr/io.h>
#include "uart.h"

int main(void) {
    DDRB |= (1 << PB0);
    uart_init(9600);                          // HC-05 default speed
    uart_puts("Ready. Send 1 or 0\r\n");

    while (1) {
        char c = uart_getc();                 // wait for the phone
        if (c == '1') { PORTB |= (1 << PB0); uart_puts("LED ON\r\n"); }
        if (c == '0') { PORTB &= ~(1 << PB0); uart_puts("LED OFF\r\n"); }
    }
}
