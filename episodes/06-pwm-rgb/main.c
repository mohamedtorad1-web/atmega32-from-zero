/*
  ATmega32 from Zero - Episode 6: Timer PWM: Fading and Mixing Colours
  Interface: PWM (Timer0 OC0, Timer1 OC1A/OC1B)
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - RGB red -> 220 ohm -> PB3 (OC0)
    - RGB green -> 220 ohm -> PD5 (OC1A)
    - RGB blue -> 220 ohm -> PD4 (OC1B)
    - RGB common (longest leg) -> GND
    - Potentiometer wiper -> PA0 (outer legs to 5V and GND)
*/

// Turn the knob to move around the colour wheel.
#include <avr/io.h>
#include "adc.h"

int main(void) {
    DDRB |= (1 << PB3);                       // OC0
    DDRD |= (1 << PD5) | (1 << PD4);          // OC1A, OC1B
    TCCR0 = (1 << WGM00) | (1 << WGM01) | (1 << COM01) | (1 << CS01);   // fast PWM, /8
    TCCR1A = (1 << WGM10) | (1 << COM1A1) | (1 << COM1B1);              // 8-bit fast PWM
    TCCR1B = (1 << WGM12) | (1 << CS11);                                // /8
    adc_init();

    while (1) {
        uint16_t h = (uint32_t)adc_read(0) * 765 / 1023;   // 0..765
        uint8_t r, g, b;
        if (h < 255)      { r = 255 - h; g = h;       b = 0; }
        else if (h < 510) { r = 0;       g = 510 - h; b = h - 255; }
        else              { r = h - 510; g = 0;       b = 765 - h; }
        OCR0 = r;                              // duty cycle = brightness
        OCR1A = g;
        OCR1B = b;
    }
}
