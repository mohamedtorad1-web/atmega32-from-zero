# Episode 15: LCD 16x2 in 4-bit Mode

**Interface:** Parallel 4-bit (PORTA)

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- 16x2 LCD (HD44780)
- 10k potentiometer (contrast)
- 10k potentiometer (value)

## Wiring

- LCD VSS -> GND, VDD -> 5V, V0 -> contrast pot wiper, RW -> GND
- LCD RS -> PA2, E -> PA3, D4 -> PA4, D5 -> PA5, D6 -> PA6, D7 -> PA7
- LCD backlight A -> 5V through 220 ohm, K -> GND
- Value pot wiper -> PA0

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `lcd4.c`, `adc.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
