# Episode 19: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 19-spi-74hc595.hex

19-spi-74hc595.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

19-spi-74hc595.hex: 19-spi-74hc595.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 19-spi-74hc595.hex
	avrdude -c usbasp -p m32 -U flash:w:19-spi-74hc595.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 19-spi-74hc595.elf 19-spi-74hc595.hex
