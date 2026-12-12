/*
  ATmega32 from Zero - Episode 18: SPI Part 1: 8x8 LED Matrix (MAX7219)
  Interface: SPI (PB4 SS, PB5 MOSI, PB7 SCK)
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - Matrix VCC -> 5V, GND -> GND
    - DIN -> PB5 (MOSI), CLK -> PB7 (SCK), CS -> PB4 (SS)
*/

// Draw pictures on an 8x8 LED matrix with hardware SPI.
#include <avr/io.h>
#include <util/delay.h>

static void spi_send(uint8_t reg, uint8_t data) {
    PORTB &= ~(1 << PB4);                  // CS low: start
    SPDR = reg;  while (!(SPSR & (1 << SPIF)));
    SPDR = data; while (!(SPSR & (1 << SPIF)));
    PORTB |= (1 << PB4);                   // CS high: the MAX7219 takes the data
}

static const uint8_t smile[8] = {0x3C, 0x42, 0xA5, 0x81, 0xA5, 0x99, 0x42, 0x3C};
static const uint8_t heart[8] = {0x00, 0x66, 0xFF, 0xFF, 0xFF, 0x7E, 0x3C, 0x18};

static void show(const uint8_t *img) {
    for (uint8_t r = 0; r < 8; r++) spi_send(r + 1, img[r]);
}

int main(void) {
    DDRB |= (1 << PB4) | (1 << PB5) | (1 << PB7);         // SS, MOSI, SCK outputs
    SPCR = (1 << SPE) | (1 << MSTR) | (1 << SPR0);        // SPI on, master, /16
    spi_send(0x09, 0x00);                  // no decode
    spi_send(0x0A, 0x04);                  // brightness
    spi_send(0x0B, 0x07);                  // scan all 8 rows
    spi_send(0x0C, 0x01);                  // wake up
    spi_send(0x0F, 0x00);                  // test mode off

    while (1) {
        show(smile); _delay_ms(1000);
        show(heart); _delay_ms(1000);
    }
}
