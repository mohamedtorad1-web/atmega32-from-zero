# Episode 14: Bluetooth Control from Your Phone (HC-05)

**Interface:** USART

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- HC-05 Bluetooth module
- 1k and 2k resistors
- LED + 220 ohm
- Phone with a Bluetooth serial app

## Wiring

- HC-05 VCC -> 5V, GND -> GND
- HC-05 TXD -> PD0 (RXD)
- PD1 (TXD) -> 1k -> HC-05 RXD, with 2k from HC-05 RXD to GND (divides 5V to about 3.3V)
- LED: PB0 via 220 ohm
- Disconnect the USB serial adapter: the HC-05 uses the USART now

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

Uses the shared drivers in [`common/`](../../common): `uart.c`.

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
