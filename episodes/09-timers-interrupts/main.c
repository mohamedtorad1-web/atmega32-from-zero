/*
  ATmega32 from Zero - Episode 9: Timer Interrupts and External Interrupts
  Interface: Timer0 CTC ISR + INT0
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - LED 1: PB0 via 220 ohm
    - LED 2: PB1 via 220 ohm
    - Button: PD2 (INT0) and GND
*/

// A 1 ms system tick with Timer0, and a button on INT0.
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include "uart.h"

volatile uint32_t ms = 0;
volatile uint16_t presses = 0;

ISR(TIMER0_COMP_vect) { ms++; }           // runs every 1 ms
ISR(INT0_vect) { presses++; }             // runs on each falling edge

int main(void) {
    DDRB |= (1 << PB0) | (1 << PB1);
    PORTD |= (1 << PD2);                  // pull-up for the button
    TCCR0 = (1 << WGM01) | (1 << CS01) | (1 << CS00);   // CTC, /64
    OCR0 = 249;                           // 16 MHz / 64 / 250 = 1000 Hz
    TIMSK = (1 << OCIE0);
    MCUCR = (1 << ISC01);                 // INT0 on a falling edge
    GICR = (1 << INT0);
    uart_init(9600);
    sei();                                // enable interrupts

    uint32_t t1 = 0, t2 = 0;
    uint16_t shown = 0;
    while (1) {
        uint32_t now;
        cli(); now = ms; sei();
        if (now - t1 >= 500) { t1 = now; PORTB ^= (1 << PB0); }
        if (now - t2 >= 130) { t2 = now; PORTB ^= (1 << PB1); }
        if (presses != shown) { shown = presses; printf("presses: %u\n", shown); }
    }
}
