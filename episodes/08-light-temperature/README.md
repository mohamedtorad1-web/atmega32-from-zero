# Episode 8: ADC Sensors: Light and Temperature

**Interface:** ADC (PA0, PA1)

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- LDR (light-dependent resistor)
- 10k resistor
- LM35 temperature sensor
- LED + 220 ohm
- USB-to-TTL serial adapter

## Wiring

- LDR: one leg -> 5V, other leg -> PA0 and through 10k -> GND (voltage divider)
- LM35 (flat side facing you): left -> 5V, middle -> PA1, right -> GND
- LED: PB0 via 220 ohm

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `adc.c`, `uart.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
