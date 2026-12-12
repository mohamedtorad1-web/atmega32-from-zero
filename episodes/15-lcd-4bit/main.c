/*
  ATmega32 from Zero - Episode 15: LCD 16x2 in 4-bit Mode
  Interface: Parallel 4-bit (PORTA)
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - LCD VSS -> GND, VDD -> 5V, V0 -> contrast pot wiper, RW -> GND
    - LCD RS -> PA2, E -> PA3, D4 -> PA4, D5 -> PA5, D6 -> PA6, D7 -> PA7
    - LCD backlight A -> 5V through 220 ohm, K -> GND
    - Value pot wiper -> PA0
*/

// Show text and a live value on a 16x2 LCD.
#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include "lcd4.h"
#include "adc.h"

int main(void) {
    char line[17];
    lcd_init();
    adc_init();
    lcd_puts("Torad Robo Kids");

    while (1) {
        uint16_t v = adc_read(0);
        snprintf(line, sizeof line, "Value: %4u", v);
        lcd_goto(1, 0);                     // second line
        lcd_puts(line);
        _delay_ms(200);
    }
}
