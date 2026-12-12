# Episode 16: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c $(COMMON)/twi.c $(COMMON)/adc.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 16-twi-oled.hex

16-twi-oled.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

16-twi-oled.hex: 16-twi-oled.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 16-twi-oled.hex
	avrdude -c usbasp -p m32 -U flash:w:16-twi-oled.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 16-twi-oled.elf 16-twi-oled.hex
