# Episode 9: Timer Interrupts and External Interrupts

**Interface:** Timer0 CTC ISR + INT0

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- 2 LEDs + 220 ohm
- Push button
- USB-to-TTL serial adapter

## Wiring

- LED 1: PB0 via 220 ohm
- LED 2: PB1 via 220 ohm
- Button: PD2 (INT0) and GND

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `uart.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
