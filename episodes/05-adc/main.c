/*
  ATmega32 from Zero - Episode 5: The ADC: Reading a Potentiometer
  Interface: ADC (PA0)
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - Potentiometer outer legs -> 5V and GND
    - Middle leg (wiper) -> PA0 (ADC0)
    - AREF (pin 32) -> 100 nF -> GND
    - Serial adapter as in Episode 4
*/

// Read the potentiometer on ADC0 and print the voltage.
#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include "uart.h"

int main(void) {
    uart_init(9600);
    ADMUX = (1 << REFS0);                                // reference = AVCC, channel 0
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);  // ADC on, /128

    while (1) {
        ADCSRA |= (1 << ADSC);                           // start a conversion
        while (ADCSRA & (1 << ADSC));                    // wait for it
        uint16_t raw = ADC;                              // 0..1023
        uint16_t mv = (uint32_t)raw * 5000 / 1023;       // millivolts
        printf("raw %4u  =  %u.%02u V\n", raw, mv / 1000, (mv % 1000) / 10);
        _delay_ms(200);
    }
}
