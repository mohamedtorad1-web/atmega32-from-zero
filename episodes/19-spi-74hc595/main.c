/*
  ATmega32 from Zero - Episode 19: SPI Part 2: 74HC595 Shift Register
  Interface: SPI as a shift-register driver
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - 74HC595 VCC (16) and MR (10) -> 5V, GND (8) and OE (13) -> GND
    - DS (14) -> PB5 (MOSI), SHCP (11) -> PB7 (SCK), STCP (12) -> PB4
    - Q0..Q7 -> 220 ohm -> LED -> GND
*/

// Eight more outputs from three pins: a running light.
#include <avr/io.h>
#include <util/delay.h>

static void out595(uint8_t value) {
    SPDR = value;
    while (!(SPSR & (1 << SPIF)));         // shift 8 bits out
    PORTB |= (1 << PB4);                   // latch pulse: copy to Q0..Q7
    PORTB &= ~(1 << PB4);
}

int main(void) {
    DDRB |= (1 << PB4) | (1 << PB5) | (1 << PB7);
    SPCR = (1 << SPE) | (1 << MSTR);       // SPI master, /4

    uint8_t pos = 0;
    int8_t dir = 1;
    while (1) {
        out595(1 << pos);
        _delay_ms(80);
        pos += dir;
        if (pos == 7 || pos == 0) dir = -dir;
    }
}
