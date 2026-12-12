# Episode 12: DC Motors with the L298N Driver

**Interface:** Timer0 PWM + direction pins

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- L298N motor driver
- DC motor (3-6 V)
- 6-9 V battery pack
- 10k potentiometer

## Wiring

- L298N ENA -> PB3 (OC0, remove the ENA jumper), IN1 -> PB0, IN2 -> PB1
- Motor -> OUT1 and OUT2
- Battery + -> L298N 12V input, battery - -> L298N GND and ATmega32 GND (shared ground)
- Potentiometer wiper -> PA0
- Never power the motor from the 5V rail of the chip

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `adc.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
