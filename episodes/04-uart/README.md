# Episode 4: UART: Talk to Your Computer

**Interface:** USART (PD0 RXD, PD1 TXD)

## Parts

- ATmega32 on a breadboard with its 16 MHz crystal (from Episode 1)
- USBasp programmer
- USB-to-TTL serial adapter (CH340 or CP2102)
- LED + 220 ohm resistor

## Wiring

- Adapter TX -> PD0 (RXD), adapter RX -> PD1 (TXD), adapter GND -> GND
- LED: PB0 via 220 ohm
- Open a serial terminal at 9600 baud

## Build and upload

```
make          # compile
make flash    # upload with the USBasp
```

First time with a new chip? Run `make fuses` once to switch to the 16 MHz crystal and turn JTAG off.
