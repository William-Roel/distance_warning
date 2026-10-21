
MCU = atmega328p
F_CPU = 16000000UL

CC = avr-gcc
OBJCOPY = avr-objcopy
AVRDUDE = avrdude

TARGET = c4_simulator
SRC = src/main.c src/rgb.c

PORT = COM9
BAUD = 115200

CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU) \
         -Os -Wall -Wextra -std=c11

all: build/$(TARGET).hex

build:
	mkdir -p build

build/$(TARGET).elf: $(SRC) | build
	$(CC) $(CFLAGS) $(SRC) -o $@

build/$(TARGET).hex: build/$(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

clean:
	rm -f build/$(TARGET).elf build/$(TARGET).hex

flash: build/$(TARGET).hex
	$(AVRDUDE) -p m328p -c arduino \
		-P $(PORT) -b $(BAUD) -D \
		-U flash:w:$<:i

.PHONY: all clean flash
