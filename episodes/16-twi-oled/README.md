# Episode 16: TWI (I2C) Part 1: OLED SSD1306

**Interface:** TWI on PC0 (SCL), PC1 (SDA)

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- 0.96 inch OLED 128x64 (SSD1306, I2C)
- 10k potentiometer

## Wiring

- OLED GND -> GND, VCC -> 5V (check your module accepts 5V)
- OLED SDA -> PC1 (SDA), SCL -> PC0 (SCL)
- Potentiometer wiper -> PA0

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `twi.c`, `adc.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
