# Episode 3: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 03-push-button.hex

03-push-button.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

03-push-button.hex: 03-push-button.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 03-push-button.hex
	avrdude -c usbasp -p m32 -U flash:w:03-push-button.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 03-push-button.elf 03-push-button.hex
