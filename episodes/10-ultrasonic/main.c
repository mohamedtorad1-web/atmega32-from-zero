/*
  ATmega32 from Zero - Episode 10: Measuring Distance with the HC-SR04
  Interface: Timer1 as a stopwatch
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - HC-SR04 VCC -> 5V, GND -> GND
    - TRIG -> PB0, ECHO -> PD6
    - Buzzer + -> PB1 (optional)
*/

// Measure distance by timing the echo with Timer1 (0.5 us per tick).
#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include "uart.h"

static uint16_t distance_cm(void) {
    PORTB |= (1 << PB0); _delay_us(10); PORTB &= ~(1 << PB0);   // 10 us trigger
    uint16_t guard = 0;
    while (!(PIND & (1 << PD6))) if (++guard > 60000) return 0; // wait for echo
    TCNT1 = 0;
    TCCR1B = (1 << CS11);                                       // start, /8
    while (PIND & (1 << PD6)) if (TCNT1 > 60000) break;         // echo high
    TCCR1B = 0;                                                 // stop
    return TCNT1 / 116;                                         // (ticks / 2) / 58
}

int main(void) {
    DDRB |= (1 << PB0) | (1 << PB1);
    uart_init(9600);

    while (1) {
        uint16_t cm = distance_cm();
        printf("%u cm\n", cm);
        if (cm > 0 && cm < 20) { PORTB |= (1 << PB1); _delay_ms(40); PORTB &= ~(1 << PB1); }
        uint16_t wait = (cm > 0 && cm < 20) ? cm * 10 : 200;   // closer = faster beeps
        while (wait--) _delay_ms(1);
    }
}
