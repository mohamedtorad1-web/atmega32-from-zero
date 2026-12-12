/*
  ATmega32 from Zero - Episode 11: Servo Control with 16-bit PWM
  Interface: Timer1 fast PWM (ICR1 = 50 Hz)
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - Servo brown/black -> GND, red -> 5V, orange/yellow -> PD5 (OC1A)
    - Potentiometer wiper -> PA0 (outer legs to 5V and GND)
    - Tip: power bigger servos from a separate 5V supply with a shared GND
*/

// Timer1 makes a 50 Hz servo signal on OC1A.
#include <avr/io.h>
#include "adc.h"

int main(void) {
    DDRD |= (1 << PD5);
    TCCR1A = (1 << COM1A1) | (1 << WGM11);                // fast PWM, TOP = ICR1
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11);   // prescaler 8: 0.5 us ticks
    ICR1 = 39999;                                         // 20 ms period = 50 Hz
    adc_init();

    while (1) {
        uint16_t pot = adc_read(0);
        OCR1A = 1000 + (uint32_t)pot * 4000 / 1023;       // 0.5 ms .. 2.5 ms pulse
    }
}
