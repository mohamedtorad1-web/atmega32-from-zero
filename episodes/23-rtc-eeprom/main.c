/*
  ATmega32 from Zero - Episode 23: RTC DS3231 and Saving Data in EEPROM
  Interface: TWI + internal EEPROM
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - DS3231 VCC -> 5V, GND -> GND, SDA -> PC1, SCL -> PC0
    - Button: PD2 and GND
    - Keep coin batteries away from small children
*/

// A clock from the DS3231 and a press counter that survives power cuts.
#include <avr/io.h>
#include <avr/eeprom.h>
#include <stdio.h>
#include <util/delay.h>
#include "twi.h"
#include "uart.h"

#define RTC 0x68
uint16_t EEMEM saved_count;

static uint8_t bcd(uint8_t v) { return (v >> 4) * 10 + (v & 15); }

int main(void) {
    uint8_t t[3];
    PORTD |= (1 << PD2);
    twi_init();
    uart_init(9600);
    uint16_t count = eeprom_read_word(&saved_count);   // read the saved number
    if (count == 0xFFFF) count = 0;                    // a new chip reads 0xFFFF

    while (1) {
        if (!(PIND & (1 << PD2))) {
            count++;
            eeprom_update_word(&saved_count, count);   // save it
            while (!(PIND & (1 << PD2)));
            _delay_ms(30);
        }
        twi_read_regs(RTC, 0x00, t, 3);                // seconds, minutes, hours
        printf("%02u:%02u:%02u  presses: %u\n", bcd(t[2] & 0x3F), bcd(t[1]), bcd(t[0] & 0x7F), count);
        _delay_ms(500);
    }
}
