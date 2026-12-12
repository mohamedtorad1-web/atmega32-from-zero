/*
  ATmega32 from Zero - Episode 1: Meet the ATmega32 and Blink an LED
  Interface: Digital output (PORTB)
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - Power: pins 10 (VCC) and 30 (AVCC) -> 5V, pins 11 and 31 (GND) -> GND, 100 nF near each pair
    - Crystal between pins 12 (XTAL2) and 13 (XTAL1), 22 pF from each crystal leg to GND
    - RESET (pin 9) -> 10k -> 5V
    - USBasp: MOSI -> PB5, MISO -> PB6, SCK -> PB7, RST -> pin 9, VCC -> 5V, GND -> GND
    - LED long leg -> 220 ohm -> PB0 (pin 1), short leg -> GND
*/

// Blink an LED on PB0 once per second.
#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    DDRB |= (1 << PB0);          // PB0 is an output

    while (1) {
        PORTB |= (1 << PB0);     // LED on
        _delay_ms(1000);
        PORTB &= ~(1 << PB0);    // LED off
        _delay_ms(1000);
    }
}
