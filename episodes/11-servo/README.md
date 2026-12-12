# Episode 11: Servo Control with 16-bit PWM

**Interface:** Timer1 fast PWM (ICR1 = 50 Hz)

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- SG90 micro servo
- 10k potentiometer

## Wiring

- Servo brown/black -> GND, red -> 5V, orange/yellow -> PD5 (OC1A)
- Potentiometer wiper -> PA0 (outer legs to 5V and GND)
- Tip: power bigger servos from a separate 5V supply with a shared GND

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `adc.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
