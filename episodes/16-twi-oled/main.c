/*
  ATmega32 from Zero - Episode 16: TWI (I2C) Part 1: OLED SSD1306
  Interface: TWI on PC0 (SCL), PC1 (SDA)
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - OLED GND -> GND, VCC -> 5V (check your module accepts 5V)
    - OLED SDA -> PC1 (SDA), SCL -> PC0 (SCL)
    - Potentiometer wiper -> PA0
*/

// Draw a bar graph on the OLED, column by column.
#include <avr/io.h>
#include "twi.h"
#include "adc.h"

#define OLED 0x3C

static void cmd(uint8_t c) { twi_write_reg(OLED, 0x00, c); }

static void oled_init(void) {
    static const uint8_t init[] = {0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40, 0x8D, 0x14,
                                   0x20, 0x00, 0xA1, 0xC8, 0xDA, 0x12, 0x81, 0xCF, 0xD9, 0xF1,
                                   0xDB, 0x40, 0xA4, 0xA6, 0xAF};
    for (uint8_t i = 0; i < sizeof init; i++) cmd(init[i]);
}

static void draw_bar(uint8_t width) {
    cmd(0x21); cmd(0); cmd(127);          // columns 0..127
    cmd(0x22); cmd(3); cmd(4);            // pages 3..4 (the middle rows)
    twi_start(OLED << 1);
    twi_write(0x40);                      // data follows
    for (uint16_t i = 0; i < 256; i++) {
        uint8_t col = i & 127;
        twi_write(col < width ? 0xFF : (col == 127 ? 0xFF : 0x00));
    }
    twi_stop();
}

int main(void) {
    twi_init();
    adc_init();
    oled_init();
    while (1) {
        draw_bar((uint32_t)adc_read(0) * 127 / 1023);
    }
}
