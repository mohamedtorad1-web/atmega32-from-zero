/*
  ATmega32 from Zero - Episode 22: Keypad Scanning: A Password Lock
  Interface: Row/column scanning
  Channel: Torad Robo Kids - https://www.youtube.com/@toradrobokids-u1x
  Code: https://github.com/mohamedtorad1-web/atmega32-from-zero
  Clock: 16 MHz crystal (fuses: lfuse 0xFF, hfuse 0xC9)

  Wiring:
    - Keypad rows R1-R4 -> PA0, PA1, PA2, PA3
    - Keypad columns C1-C4 -> PA4, PA5, PA6, PA7
    - Green LED: PB0, red LED: PB1 (each via 220 ohm)
    - Servo signal -> PD5 (optional)
*/

// Type 1234 then # to unlock.
#include <avr/io.h>
#include <string.h>
#include <util/delay.h>

static const char map[4][4] = {{'1','2','3','A'}, {'4','5','6','B'}, {'7','8','9','C'}, {'*','0','#','D'}};

static char key(void) {
    for (uint8_t r = 0; r < 4; r++) {
        DDRA = (1 << r);                  // drive one row LOW, others float
        PORTA = 0xF0;                     // pull-ups on the columns
        _delay_us(5);
        uint8_t cols = ~PINA >> 4 & 0x0F;
        for (uint8_t c = 0; c < 4; c++)
            if (cols & (1 << c)) { while (~PINA >> 4 & 0x0F); _delay_ms(30); return map[r][c]; }
    }
    return 0;
}

static void servo(uint16_t pulse) { OCR1A = pulse; }

int main(void) {
    char typed[9] = "";
    uint8_t n = 0;
    DDRB |= 0x03;
    DDRD |= (1 << PD5);
    TCCR1A = (1 << COM1A1) | (1 << WGM11);
    TCCR1B = (1 << WGM13) | (1 << WGM12) | (1 << CS11);
    ICR1 = 39999;
    servo(1000);                          // locked

    while (1) {
        char k = key();
        if (!k) continue;
        if (k == '#') {
            if (strcmp(typed, "1234") == 0) { PORTB |= 1; servo(3000); _delay_ms(3000); servo(1000); PORTB &= ~1; }
            else { PORTB |= 2; _delay_ms(1000); PORTB &= ~2; }
            n = 0; typed[0] = 0;
        } else if (n < 8) { typed[n++] = k; typed[n] = 0; }
    }
}
