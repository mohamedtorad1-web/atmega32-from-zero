# Episode 6: Timer PWM: Fading and Mixing Colours

**Interface:** PWM (Timer0 OC0, Timer1 OC1A/OC1B)

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- Common-cathode RGB LED
- 3 x 220 ohm resistors
- 10k potentiometer

## Wiring

- RGB red -> 220 ohm -> PB3 (OC0)
- RGB green -> 220 ohm -> PD5 (OC1A)
- RGB blue -> 220 ohm -> PD4 (OC1B)
- RGB common (longest leg) -> GND
- Potentiometer wiper -> PA0 (outer legs to 5V and GND)

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `adc.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
