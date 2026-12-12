/*
  ATmega32 from Zero - Episode 7: Timer CTC: Making Music
  Interface: Timer1 CTC on OC1A
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - Buzzer + -> PD5 (OC1A), buzzer - -> GND
    - Button: PD2 and GND
*/

// Timer1 in CTC mode toggles OC1A to make a tone.
#include <avr/io.h>
#include <util/delay.h>

static void tone(uint16_t hz, uint16_t ms) {
    OCR1A = (F_CPU / 2 / 8 / hz) - 1;         // toggle twice per period, /8
    TCCR1A = (1 << COM1A0);                   // toggle OC1A on compare match
    TCCR1B = (1 << WGM12) | (1 << CS11);      // CTC mode, prescaler 8
    while (ms--) _delay_ms(1);
    TCCR1A = 0;                               // silence
    _delay_ms(40);
}

static const uint16_t notes[] = {262, 294, 330, 349, 392, 392, 440, 392};
static const uint16_t beats[] = {300, 300, 300, 300, 450, 450, 300, 600};

int main(void) {
    DDRD |= (1 << PD5);
    PORTD |= (1 << PD2);                      // button pull-up

    while (1) {
        if (!(PIND & (1 << PD2))) {
            for (uint8_t i = 0; i < 8; i++) tone(notes[i], beats[i]);
        }
    }
}
