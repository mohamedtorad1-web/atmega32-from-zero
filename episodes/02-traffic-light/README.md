# Episode 2: Ports and a Traffic Light

**Interface:** Digital output (PORTB)

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- Red, yellow and green LEDs
- 3 x 220 ohm resistors

## Wiring

- Red LED long leg -> 220 ohm -> PB0
- Yellow LED long leg -> 220 ohm -> PB1
- Green LED long leg -> 220 ohm -> PB2
- All LED short legs -> GND

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
