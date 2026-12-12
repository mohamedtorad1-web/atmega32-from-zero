# Episode 17: TWI (I2C) Part 2: Motion Sensor MPU6050

**Interface:** TWI

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- MPU6050 module (GY-521)
- USB-to-TTL serial adapter

## Wiring

- MPU6050 VCC -> 5V, GND -> GND
- SDA -> PC1, SCL -> PC0

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `twi.c`, `uart.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
