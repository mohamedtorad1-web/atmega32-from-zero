# Episode 23: RTC DS3231 and Saving Data in EEPROM

**Interface:** TWI + internal EEPROM

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- DS3231 RTC module with a coin cell (fitted by an adult)
- Push button
- USB-to-TTL serial adapter

## Wiring

- DS3231 VCC -> 5V, GND -> GND, SDA -> PC1, SCL -> PC0
- Button: PD2 and GND
- Keep coin batteries away from small children

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `twi.c`, `uart.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
