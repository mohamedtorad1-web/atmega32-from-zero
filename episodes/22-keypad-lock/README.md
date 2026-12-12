# Episode 22: Keypad Scanning: A Password Lock

**Interface:** Row/column scanning

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- 4x4 membrane keypad
- Green and red LEDs + 220 ohm
- SG90 servo (optional, as the lock)

## Wiring

- Keypad rows R1-R4 -> PA0, PA1, PA2, PA3
- Keypad columns C1-C4 -> PA4, PA5, PA6, PA7
- Green LED: PB0, red LED: PB1 (each via 220 ohm)
- Servo signal -> PD5 (optional)

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
