# Episode 12: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c $(COMMON)/adc.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 12-dc-motor-l298n.hex

12-dc-motor-l298n.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

12-dc-motor-l298n.hex: 12-dc-motor-l298n.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 12-dc-motor-l298n.hex
	avrdude -c usbasp -p m32 -U flash:w:12-dc-motor-l298n.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 12-dc-motor-l298n.elf 12-dc-motor-l298n.hex
