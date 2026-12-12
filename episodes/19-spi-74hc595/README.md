# Episode 19: SPI Part 2: 74HC595 Shift Register

**Interface:** SPI as a shift-register driver

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- 74HC595 shift register
- 8 LEDs + 8 x 220 ohm
- 100 nF capacitor

## Wiring

- 74HC595 VCC (16) and MR (10) -> 5V, GND (8) and OE (13) -> GND
- DS (14) -> PB5 (MOSI), SHCP (11) -> PB7 (SCK), STCP (12) -> PB4
- Q0..Q7 -> 220 ohm -> LED -> GND

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
