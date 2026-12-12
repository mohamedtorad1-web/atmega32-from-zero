# Episode 7: Timer CTC: Making Music

**Interface:** Timer1 CTC on OC1A

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- Passive buzzer
- Push button

## Wiring

- Buzzer + -> PD5 (OC1A), buzzer - -> GND
- Button: PD2 and GND

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
