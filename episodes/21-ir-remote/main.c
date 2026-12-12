/*
  ATmega32 from Zero - Episode 21: Infrared Remote Control (NEC)
  Interface: INT0 + Timer1 pulse timing
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - Receiver OUT -> PD2 (INT0), GND -> GND, VCC -> 5V
    - LEDs: PB0, PB1 and PB2 (each via 220 ohm)
*/

// Decode NEC remote buttons by timing the gaps between pulses.
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdio.h>
#include "uart.h"

volatile uint32_t bits = 0;
volatile uint8_t count = 0, ready = 0;

ISR(INT0_vect) {                          // every falling edge
    uint16_t t = TCNT1;                   // 4 us per tick (prescaler 64)
    TCNT1 = 0;
    if (t > 3000 / 4 && t < 15000 / 4) { count = 0; bits = 0; return; }  // leader
    if (count < 32) {
        bits >>= 1;
        if (t > 1700 / 4) bits |= 0x80000000UL;   // long gap = 1
        if (++count == 32) ready = 1;
    }
}

int main(void) {
    DDRB |= 0x07;
    TCCR1B = (1 << CS11) | (1 << CS10);   // Timer1 free running, /64
    MCUCR = (1 << ISC01);                 // INT0 falling edge
    GICR = (1 << INT0);
    uart_init(9600);
    sei();

    const uint8_t keys[3] = {0x0C, 0x18, 0x5E};   // put your remote's codes here
    while (1) {
        if (ready) {
            uint8_t cmd = (bits >> 16) & 0xFF;
            ready = 0;
            printf("command 0x%02X\n", cmd);
            for (uint8_t i = 0; i < 3; i++) if (cmd == keys[i]) PORTB ^= (1 << i);
        }
    }
}
