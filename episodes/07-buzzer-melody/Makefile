# Episode 7: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 07-buzzer-melody.hex

07-buzzer-melody.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

07-buzzer-melody.hex: 07-buzzer-melody.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 07-buzzer-melody.hex
	avrdude -c usbasp -p m32 -U flash:w:07-buzzer-melody.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 07-buzzer-melody.elf 07-buzzer-melody.hex
