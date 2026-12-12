# Episode 10: Measuring Distance with the HC-SR04

**Interface:** Timer1 as a stopwatch

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- HC-SR04 ultrasonic sensor
- Buzzer (optional)
- USB-to-TTL serial adapter

## Wiring

- HC-SR04 VCC -> 5V, GND -> GND
- TRIG -> PB0, ECHO -> PD6
- Buzzer + -> PB1 (optional)

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `uart.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
