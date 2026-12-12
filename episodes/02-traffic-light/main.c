/*
  ATmega32 from Zero - Episode 2: Ports and a Traffic Light
  Interface: Digital output (PORTB)
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - Red LED long leg -> 220 ohm -> PB0
    - Yellow LED long leg -> 220 ohm -> PB1
    - Green LED long leg -> 220 ohm -> PB2
    - All LED short legs -> GND
*/

// A traffic light on PB0 (red), PB1 (yellow) and PB2 (green).
#include <avr/io.h>
#include <util/delay.h>

#define RED    (1 << PB0)
#define YELLOW (1 << PB1)
#define GREEN  (1 << PB2)

static void show(uint8_t lights, uint16_t ms) {
    PORTB = (PORTB & 0xF8) | lights;   // change only PB0..PB2
    while (ms--) _delay_ms(1);
}

int main(void) {
    DDRB |= RED | YELLOW | GREEN;      // three outputs at once

    while (1) {
        show(RED, 3000);
        show(RED | YELLOW, 1000);
        show(GREEN, 3000);
        show(YELLOW, 1000);
    }
}
