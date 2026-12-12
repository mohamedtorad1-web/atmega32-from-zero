# Episode 24: Final Project: A Mini Weather Station

**Interface:** TWI + ADC + LCD + UART together

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- DHT11
- 16x2 LCD (4-bit)
- DS3231 RTC (I2C)
- LDR + 10k
- USB-to-TTL serial adapter

## Wiring

- DHT11 DATA -> PD3
- LCD RS -> PA2, E -> PA3, D4..D7 -> PA4..PA7
- DS3231 SDA -> PC1, SCL -> PC0
- LDR divider output -> PA0
- All modules: VCC -> 5V, GND -> GND

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `lcd4.c`, `adc.c`, `twi.c`, `uart.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
