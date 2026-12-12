# Episode 1: Meet the ATmega32 and Blink an LED

**Interface:** Digital output (PORTB)

## Parts

- ATmega32 (DIP-40)
- 16 MHz crystal + 2 x 22 pF capacitors
- 10k resistor (reset pull-up)
- 100 nF capacitors
- USBasp programmer
- LED + 220 ohm resistor
- Breadboard and jumper wires

## Wiring

- Power: pins 10 (VCC) and 30 (AVCC) -> 5V, pins 11 and 31 (GND) -> GND, 100 nF near each pair
- Crystal between pins 12 (XTAL2) and 13 (XTAL1), 22 pF from each crystal leg to GND
- RESET (pin 9) -> 10k -> 5V
- USBasp: MOSI -> PB5, MISO -> PB6, SCK -> PB7, RST -> pin 9, VCC -> 5V, GND -> GND
- LED long leg -> 220 ohm -> PB0 (pin 1), short leg -> GND

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
