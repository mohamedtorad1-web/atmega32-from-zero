# Episode 5: The ADC: Reading a Potentiometer

**Interface:** ADC (PA0)

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- 10k potentiometer
- USB-to-TTL serial adapter

## Wiring

- Potentiometer outer legs -> 5V and GND
- Middle leg (wiper) -> PA0 (ADC0)
- AREF (pin 32) -> 100 nF -> GND
- Serial adapter as in Episode 4

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `uart.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
