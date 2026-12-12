# Episode 13: Stepper Motor 28BYJ-48 with ULN2003

**Interface:** Digital output sequence

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- 28BYJ-48 stepper motor
- ULN2003 driver board
- External 5V supply (recommended)

## Wiring

- ULN2003 IN1 -> PA4, IN2 -> PA5, IN3 -> PA6, IN4 -> PA7
- ULN2003 + -> 5V, - -> GND
- Plug the motor into the driver board

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
