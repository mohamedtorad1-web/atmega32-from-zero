# Episode 3: Inputs, Pull-ups and Debouncing

**Interface:** Digital input (PIND)

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- Push button
- LED + 220 ohm resistor

## Wiring

- Button: one leg -> PD2, other leg -> GND (internal pull-up)
- LED long leg -> 220 ohm -> PB0, short leg -> GND

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
