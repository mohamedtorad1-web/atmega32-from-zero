/*
  ATmega32 from Zero - Episode 20: Single-Wire Sensors: DHT11 and DS18B20
  Interface: Bit-banged timing protocols
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - DHT11: VCC -> 5V, DATA -> PD3, GND -> GND
    - DS18B20: GND -> GND, DQ -> PD4, VDD -> 5V
    - 4.7k pull-up between DS18B20 DQ and 5V
*/

// Read two sensors that each use one data wire.
#include <avr/io.h>
#include <stdio.h>
#include <util/delay.h>
#include "uart.h"

#define OW_LOW()  (DDRD |= (1 << PD4))
#define OW_REL()  (DDRD &= ~(1 << PD4))
#define OW_READ() (PIND & (1 << PD4))

static uint8_t ow_reset(void) {
    OW_LOW(); _delay_us(480); OW_REL(); _delay_us(70);
    uint8_t present = !OW_READ(); _delay_us(410);
    return present;
}
static void ow_write(uint8_t b) {
    for (uint8_t i = 0; i < 8; i++, b >>= 1) {
        OW_LOW();
        if (b & 1) { _delay_us(6); OW_REL(); _delay_us(64); }    // write 1: short low
        else       { _delay_us(60); OW_REL(); _delay_us(10); }   // write 0: long low
    }
}
static uint8_t ow_read(void) {
    uint8_t b = 0;
    for (uint8_t i = 0; i < 8; i++) {
        OW_LOW(); _delay_us(6); OW_REL(); _delay_us(9);
        if (OW_READ()) b |= (1 << i);
        _delay_us(55);
    }
    return b;
}

static uint8_t dht_read(uint8_t *hum, uint8_t *temp) {
    uint8_t d[5] = {0};
    DDRD |= (1 << PD3); PORTD &= ~(1 << PD3); _delay_ms(20);   // start signal
    DDRD &= ~(1 << PD3); PORTD |= (1 << PD3); _delay_us(40);
    if (PIND & (1 << PD3)) return 1;                           // no answer
    while (!(PIND & (1 << PD3)));
    while (PIND & (1 << PD3));
    for (uint8_t i = 0; i < 40; i++) {
        while (!(PIND & (1 << PD3)));
        _delay_us(35);                                         // long pulse = 1
        if (PIND & (1 << PD3)) d[i / 8] |= (1 << (7 - i % 8));
        while (PIND & (1 << PD3));
    }
    *hum = d[0]; *temp = d[2];
    return (uint8_t)(d[0] + d[1] + d[2] + d[3]) != d[4];      // checksum
}

int main(void) {
    uint8_t h, t;
    uart_init(9600);
    while (1) {
        ow_reset(); ow_write(0xCC); ow_write(0x44);            // start conversion
        _delay_ms(750);
        ow_reset(); ow_write(0xCC); ow_write(0xBE);            // read scratchpad
        int16_t raw = ow_read() | (ow_read() << 8);
        if (dht_read(&h, &t) == 0) printf("DHT11: %u C  %u %%   ", t, h);
        printf("DS18B20: %d.%d C\n", raw >> 4, ((raw & 15) * 10) >> 4);
        _delay_ms(1250);
    }
}
