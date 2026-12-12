/*
  ATmega32 from Zero - Episode 13: Stepper Motor 28BYJ-48 with ULN2003
  Interface: Digital output sequence
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - ULN2003 IN1 -> PA4, IN2 -> PA5, IN3 -> PA6, IN4 -> PA7
    - ULN2003 + -> 5V, - -> GND
    - Plug the motor into the driver board
*/

// Half-step sequence: 4096 half-steps = one full turn.
#include <avr/io.h>
#include <util/delay.h>

static const uint8_t seq[8] = {0x1, 0x3, 0x2, 0x6, 0x4, 0xC, 0x8, 0x9};

static void step(int16_t n) {
    static uint8_t i = 0;
    while (n != 0) {
        i = (n > 0) ? (i + 1) & 7 : (i - 1) & 7;
        PORTA = (PORTA & 0x0F) | (seq[i] << 4);   // coils on PA4..PA7
        _delay_ms(2);
        n += (n > 0) ? -1 : 1;
    }
    PORTA &= 0x0F;                                // coils off, motor stays cool
}

int main(void) {
    DDRA |= 0xF0;
    while (1) {
        step(4096);                               // one turn forward
        _delay_ms(500);
        step(-4096);                              // one turn back
        _delay_ms(500);
    }
}
