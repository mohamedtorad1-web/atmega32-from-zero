/*
  ATmega32 from Zero - Episode 12: DC Motors with the L298N Driver
  Interface: Timer0 PWM + direction pins
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - L298N ENA -> PB3 (OC0, remove the ENA jumper), IN1 -> PB0, IN2 -> PB1
    - Motor -> OUT1 and OUT2
    - Battery + -> L298N 12V input, battery - -> L298N GND and ATmega32 GND (shared ground)
    - Potentiometer wiper -> PA0
    - Never power the motor from the 5V rail of the chip
*/

// Speed and direction from one knob: middle = stop.
#include <avr/io.h>
#include <stdlib.h>
#include "adc.h"

int main(void) {
    DDRB |= (1 << PB0) | (1 << PB1) | (1 << PB3);
    TCCR0 = (1 << WGM00) | (1 << WGM01) | (1 << COM01) | (1 << CS01);   // fast PWM on OC0
    adc_init();

    while (1) {
        int16_t v = (int16_t)adc_read(0) - 512;          // -512 .. 511
        if (v > 0) { PORTB |= (1 << PB0); PORTB &= ~(1 << PB1); }
        else       { PORTB &= ~(1 << PB0); PORTB |= (1 << PB1); }
        uint16_t speed = abs(v) / 2;                     // 0 .. 256
        OCR0 = speed > 255 ? 255 : speed;
    }
}
