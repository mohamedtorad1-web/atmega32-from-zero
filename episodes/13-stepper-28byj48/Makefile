# Episode 13: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 13-stepper-28byj48.hex

13-stepper-28byj48.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

13-stepper-28byj48.hex: 13-stepper-28byj48.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 13-stepper-28byj48.hex
	avrdude -c usbasp -p m32 -U flash:w:13-stepper-28byj48.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 13-stepper-28byj48.elf 13-stepper-28byj48.hex
