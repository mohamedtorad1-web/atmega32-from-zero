# Episode 20: Single-Wire Sensors: DHT11 and DS18B20

**Interface:** Bit-banged timing protocols

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- DHT11 sensor
- DS18B20 temperature sensor
- 4.7k resistor
- USB-to-TTL serial adapter

## Wiring

- DHT11: VCC -> 5V, DATA -> PD3, GND -> GND
- DS18B20: GND -> GND, DQ -> PD4, VDD -> 5V
- 4.7k pull-up between DS18B20 DQ and 5V

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `uart.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
