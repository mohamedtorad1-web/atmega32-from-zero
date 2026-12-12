# Episode 15: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c $(COMMON)/lcd4.c $(COMMON)/adc.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 15-lcd-4bit.hex

15-lcd-4bit.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

15-lcd-4bit.hex: 15-lcd-4bit.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 15-lcd-4bit.hex
	avrdude -c usbasp -p m32 -U flash:w:15-lcd-4bit.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 15-lcd-4bit.elf 15-lcd-4bit.hex
