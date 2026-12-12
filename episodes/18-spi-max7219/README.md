# Episode 18: SPI Part 1: 8x8 LED Matrix (MAX7219)

**Interface:** SPI (PB4 SS, PB5 MOSI, PB7 SCK)

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- MAX7219 8x8 LED matrix module

## Wiring

- Matrix VCC -> 5V, GND -> GND
- DIN -> PB5 (MOSI), CLK -> PB7 (SCK), CS -> PB4 (SS)

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
