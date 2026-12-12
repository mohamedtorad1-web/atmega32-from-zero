/*
  ATmega32 from Zero - Episode 24: Final Project: A Mini Weather Station
  Interface: TWI + ADC + LCD + UART together
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - DHT11 DATA -> PD3
    - LCD RS -> PA2, E -> PA3, D4..D7 -> PA4..PA7
    - DS3231 SDA -> PC1, SCL -> PC0
    - LDR divider output -> PA0
    - All modules: VCC -> 5V, GND -> GND
*/

// Show the weather on the LCD and log it to the computer.
#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include "lcd4.h"
#include "adc.h"
#include "twi.h"
#include "uart.h"

static uint8_t dht_read(uint8_t *hum, uint8_t *temp) {
    uint8_t d[5] = {0};
    DDRD |= (1 << PD3); PORTD &= ~(1 << PD3); _delay_ms(20);
    DDRD &= ~(1 << PD3); PORTD |= (1 << PD3); _delay_us(40);
    if (PIND & (1 << PD3)) return 1;
    while (!(PIND & (1 << PD3)));
    while (PIND & (1 << PD3));
    for (uint8_t i = 0; i < 40; i++) {
        while (!(PIND & (1 << PD3)));
        _delay_us(35);
        if (PIND & (1 << PD3)) d[i / 8] |= (1 << (7 - i % 8));
        while (PIND & (1 << PD3));
    }
    *hum = d[0]; *temp = d[2];
    return (uint8_t)(d[0] + d[1] + d[2] + d[3]) != d[4];
}

static uint8_t bcd(uint8_t v) { return (v >> 4) * 10 + (v & 15); }

int main(void) {
    char line[17];
    uint8_t h = 0, t = 0, clk[3];
    lcd_init(); adc_init(); twi_init(); uart_init(9600);
    printf("time,temp_C,humidity,light\n");

    for (uint8_t n = 0; ; n++) {
        dht_read(&h, &t);
        uint16_t light = adc_read(0);
        twi_read_regs(0x68, 0x00, clk, 3);
        snprintf(line, sizeof line, "%2uC %2u%% L%4u", t, h, light);
        lcd_goto(0, 0); lcd_puts(line);
        snprintf(line, sizeof line, "%02u:%02u:%02u", bcd(clk[2] & 0x3F), bcd(clk[1]), bcd(clk[0] & 0x7F));
        lcd_goto(1, 0); lcd_puts(line);
        if (n % 5 == 0) printf("%s,%u,%u,%u\n", line, t, h, light);   // every 10 s
        _delay_ms(2000);
    }
}
