/*
  ATmega32 from Zero - Episode 3: Inputs, Pull-ups and Debouncing
  Interface: Digital input (PIND)
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - Button: one leg -> PD2, other leg -> GND (internal pull-up)
    - LED long leg -> 220 ohm -> PB0, short leg -> GND
*/

// Each press of the button on PD2 toggles the LED on PB0.
#include <avr/io.h>
#include <util/delay.h>

int main(void) {
    DDRB |= (1 << PB0);          // LED output
    DDRD &= ~(1 << PD2);         // button input
    PORTD |= (1 << PD2);         // turn on the internal pull-up

    while (1) {
        if (!(PIND & (1 << PD2))) {          // pressed: reads LOW
            _delay_ms(30);                   // wait for the bounce to stop
            if (!(PIND & (1 << PD2))) {
                PORTB ^= (1 << PB0);         // toggle the LED
                while (!(PIND & (1 << PD2)));  // wait for release
                _delay_ms(30);
            }
        }
    }
}
