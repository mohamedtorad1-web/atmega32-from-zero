# ATmega32 from Zero (AVR C)

A 24-episode beginner course for the **ATmega32** microcontroller, programmed in **C with registers** (no Arduino).
Every episode has a short video by **Torad Robo Kids** (English and Arabic subtitles) and ready-to-build code here.

## Episodes

| # | Episode | Interface |
|---|---------|-----------|
| 01 | [Meet the ATmega32 and Blink an LED](episodes/01-blink) | Digital output (PORTB) |
| 02 | [Ports and a Traffic Light](episodes/02-traffic-light) | Digital output (PORTB) |
| 03 | [Inputs, Pull-ups and Debouncing](episodes/03-push-button) | Digital input (PIND) |
| 04 | [UART: Talk to Your Computer](episodes/04-uart) | USART (PD0 RXD, PD1 TXD) |
| 05 | [The ADC: Reading a Potentiometer](episodes/05-adc) | ADC (PA0) |
| 06 | [Timer PWM: Fading and Mixing Colours](episodes/06-pwm-rgb) | PWM (Timer0 OC0, Timer1 OC1A/OC1B) |
| 07 | [Timer CTC: Making Music](episodes/07-buzzer-melody) | Timer1 CTC on OC1A |
| 08 | [ADC Sensors: Light and Temperature](episodes/08-light-temperature) | ADC (PA0, PA1) |
| 09 | [Timer Interrupts and External Interrupts](episodes/09-timers-interrupts) | Timer0 CTC ISR + INT0 |
| 10 | [Measuring Distance with the HC-SR04](episodes/10-ultrasonic) | Timer1 as a stopwatch |
| 11 | [Servo Control with 16-bit PWM](episodes/11-servo) | Timer1 fast PWM (ICR1 = 50 Hz) |
| 12 | [DC Motors with the L298N Driver](episodes/12-dc-motor-l298n) | Timer0 PWM + direction pins |
| 13 | [Stepper Motor 28BYJ-48 with ULN2003](episodes/13-stepper-28byj48) | Digital output sequence |
| 14 | [Bluetooth Control from Your Phone (HC-05)](episodes/14-bluetooth-hc05) | USART |
| 15 | [LCD 16x2 in 4-bit Mode](episodes/15-lcd-4bit) | Parallel 4-bit (PORTA) |
| 16 | [TWI (I2C) Part 1: OLED SSD1306](episodes/16-twi-oled) | TWI on PC0 (SCL), PC1 (SDA) |
| 17 | [TWI (I2C) Part 2: Motion Sensor MPU6050](episodes/17-twi-mpu6050) | TWI |
| 18 | [SPI Part 1: 8x8 LED Matrix (MAX7219)](episodes/18-spi-max7219) | SPI (PB4 SS, PB5 MOSI, PB7 SCK) |
| 19 | [SPI Part 2: 74HC595 Shift Register](episodes/19-spi-74hc595) | SPI as a shift-register driver |
| 20 | [Single-Wire Sensors: DHT11 and DS18B20](episodes/20-dht11-ds18b20) | Bit-banged timing protocols |
| 21 | [Infrared Remote Control (NEC)](episodes/21-ir-remote) | INT0 + Timer1 pulse timing |
| 22 | [Keypad Scanning: A Password Lock](episodes/22-keypad-lock) | Row/column scanning |
| 23 | [RTC DS3231 and Saving Data in EEPROM](episodes/23-rtc-eeprom) | TWI + internal EEPROM |
| 24 | [Final Project: A Mini Weather Station](episodes/24-weather-station) | TWI + ADC + LCD + UART together |

## What you need

- ATmega32 (DIP-40), 16 MHz crystal, 2 x 22 pF, 10k reset resistor, 100 nF capacitors, breadboard
- USBasp programmer (10-pin ISP)
- USB-to-TTL serial adapter (CH340 or CP2102) for the episodes that print to the computer
- The parts listed in each episode folder

## Tools

- **Windows:** Microchip Studio, or WinAVR / avr-gcc + avrdude
- **Linux:** `sudo apt install gcc-avr avr-libc avrdude make`
- **macOS:** `brew tap osx-cross/avr && brew install avr-gcc avrdude`

## Build and upload

```
cd episodes/01-blink
make fuses   # once per new chip: 16 MHz crystal, JTAG off
make         # compile
make flash   # upload with the USBasp
```

**Fuses:** `lfuse = 0xFF` (external crystal), `hfuse = 0xC9` (JTAG off, so PC2..PC5 work as normal pins).
Set the fuses only after the crystal is fitted. A chip set to "external crystal" with no crystal will not respond.

## Shared drivers (`common/`)

| File | What it does |
|------|--------------|
| `uart.c` | USART at any baud, `printf()` to the serial port |
| `adc.c` | ADC0..ADC7 with AVCC reference |
| `lcd4.c` | HD44780 16x2 LCD in 4-bit mode on PORTA |
| `twi.c` | TWI (I2C) master at 100 kHz |

## ATmega32 pins used in this course

- PB0..PB2: LEDs - PB3: OC0 (PWM) - PB4: SS - PB5: MOSI - PB6: MISO - PB7: SCK
- PD0: RXD - PD1: TXD - PD2: INT0 - PD4: OC1B - PD5: OC1A - PD6: ICP1
- PC0: SCL - PC1: SDA - PA0..PA7: ADC0..ADC7

## Safety

- Use only 5 V (USB or a regulated supply) for the chip. Never connect anything in this course to mains electricity.
- Power motors from a separate battery with a shared ground.
- Keep coin batteries away from small children.

## License

MIT - see [LICENSE](LICENSE).
