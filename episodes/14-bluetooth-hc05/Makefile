# Episode 14: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c $(COMMON)/uart.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 14-bluetooth-hc05.hex

14-bluetooth-hc05.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

14-bluetooth-hc05.hex: 14-bluetooth-hc05.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 14-bluetooth-hc05.hex
	avrdude -c usbasp -p m32 -U flash:w:14-bluetooth-hc05.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 14-bluetooth-hc05.elf 14-bluetooth-hc05.hex
