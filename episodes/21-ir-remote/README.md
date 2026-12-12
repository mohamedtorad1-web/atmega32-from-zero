# Episode 21: Infrared Remote Control (NEC)

**Interface:** INT0 + Timer1 pulse timing

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- IR receiver (VS1838B or TSOP38238)
- Any TV remote (NEC)
- 3 LEDs + 220 ohm
- USB-to-TTL serial adapter

## Wiring

- Receiver OUT -> PD2 (INT0), GND -> GND, VCC -> 5V
- LEDs: PB0, PB1 and PB2 (each via 220 ohm)

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `uart.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
