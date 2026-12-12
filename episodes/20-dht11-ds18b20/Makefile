# Episode 20: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c $(COMMON)/uart.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 20-dht11-ds18b20.hex

20-dht11-ds18b20.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

20-dht11-ds18b20.hex: 20-dht11-ds18b20.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 20-dht11-ds18b20.hex
	avrdude -c usbasp -p m32 -U flash:w:20-dht11-ds18b20.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 20-dht11-ds18b20.elf 20-dht11-ds18b20.hex
