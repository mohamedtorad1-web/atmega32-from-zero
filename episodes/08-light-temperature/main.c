/*
  ATmega32 from Zero - Episode 8: ADC Sensors: Light and Temperature
  Interface: ADC (PA0, PA1)
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - LDR: one leg -> 5V, other leg -> PA0 and through 10k -> GND (voltage divider)
    - LM35 (flat side facing you): left -> 5V, middle -> PA1, right -> GND
    - LED: PB0 via 220 ohm
*/

// A night light and a thermometer.
#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include "adc.h"
#include "uart.h"

#define DARK 300

int main(void) {
    DDRB |= (1 << PB0);
    adc_init();
    uart_init(9600);

    while (1) {
        uint16_t light = adc_read(0);
        uint16_t tenths = (uint32_t)adc_read(1) * 5000 / 1023;   // LM35: 10 mV per degree
        if (light < DARK) PORTB |= (1 << PB0); else PORTB &= ~(1 << PB0);
        printf("light %4u   temp %u.%u C\n", light, tenths / 10, tenths % 10);
        _delay_ms(500);
    }
}
