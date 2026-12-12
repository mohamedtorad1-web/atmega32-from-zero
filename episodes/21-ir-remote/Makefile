# Episode 21: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c $(COMMON)/uart.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 21-ir-remote.hex

21-ir-remote.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

21-ir-remote.hex: 21-ir-remote.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 21-ir-remote.hex
	avrdude -c usbasp -p m32 -U flash:w:21-ir-remote.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 21-ir-remote.elf 21-ir-remote.hex
