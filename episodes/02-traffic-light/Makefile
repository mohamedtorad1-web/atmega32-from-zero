# Episode 2: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 02-traffic-light.hex

02-traffic-light.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

02-traffic-light.hex: 02-traffic-light.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 02-traffic-light.hex
	avrdude -c usbasp -p m32 -U flash:w:02-traffic-light.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 02-traffic-light.elf 02-traffic-light.hex
