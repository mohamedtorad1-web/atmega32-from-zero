# Episode 17: build with `make`, then upload with `make flash` (USBasp)
MCU    = atmega32
F_CPU  = 16000000UL
COMMON = ../../common
SRC    = main.c $(COMMON)/twi.c $(COMMON)/uart.c
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -std=gnu99 -I$(COMMON)

all: 17-twi-mpu6050.hex

17-twi-mpu6050.elf: $(SRC)
	avr-gcc $(CFLAGS) -o $@ $(SRC) -lm
	avr-size $@

17-twi-mpu6050.hex: 17-twi-mpu6050.elf
	avr-objcopy -O ihex -R .eeprom $< $@

flash: 17-twi-mpu6050.hex
	avrdude -c usbasp -p m32 -U flash:w:17-twi-mpu6050.hex:i

fuses:
	avrdude -c usbasp -p m32 -U lfuse:w:0xff:m -U hfuse:w:0xc9:m

clean:
	rm -f 17-twi-mpu6050.elf 17-twi-mpu6050.hex
