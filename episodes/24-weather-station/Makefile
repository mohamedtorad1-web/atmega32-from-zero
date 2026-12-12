# Episode 24: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c $(COMMON)/lcd4.c $(COMMON)/adc.c $(COMMON)/twi.c $(COMMON)/uart.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 24-weather-station.hex

24-weather-station.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

24-weather-station.hex: 24-weather-station.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 24-weather-station.hex
	avrdude -c usbasp -p m32 -U flash:w:24-weather-station.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 24-weather-station.elf 24-weather-station.hex
