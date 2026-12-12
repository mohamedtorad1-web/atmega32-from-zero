# Episode 8: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c $(COMMON)/adc.c $(COMMON)/uart.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 08-light-temperature.hex

08-light-temperature.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

08-light-temperature.hex: 08-light-temperature.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 08-light-temperature.hex
	avrdude -c usbasp -p m32 -U flash:w:08-light-temperature.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 08-light-temperature.elf 08-light-temperature.hex
