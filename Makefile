MCU     = atmega328p
F_CPU   = 16000000UL
TARGET  = main
BUILD   = build

# Nạp chương trình: chọn 1 trong 2
PROG    = arduino          # Uno dùng bootloader; USBasp thì đổi thành usbasp
PORT    = COM3             # chỉ cần khi PROG = arduino
BAUD    = 115200

SRC_C   = $(wildcard src/*.c)
SRC_CPP = $(wildcard src/*.cpp)
OBJ     = $(SRC_C:src/%.c=$(BUILD)/%.o) $(SRC_CPP:src/%.cpp=$(BUILD)/%.o)

COMMON   = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Iinclude \
           -ffunction-sections -fdata-sections -MMD -MP
CFLAGS   = $(COMMON) -std=gnu99
CXXFLAGS = $(COMMON) -std=gnu++11 -fno-exceptions -fno-rtti
LDFLAGS  = -mmcu=$(MCU) -Wl,--gc-sections

all: $(BUILD)/$(TARGET).hex size

$(BUILD)/%.o: src/%.c
	@mkdir -p $(BUILD)
	avr-gcc $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: src/%.cpp
	@mkdir -p $(BUILD)
	avr-g++ $(CXXFLAGS) -c $< -o $@

$(BUILD)/$(TARGET).elf: $(OBJ)
	avr-g++ $(LDFLAGS) $^ -o $@

$(BUILD)/$(TARGET).hex: $(BUILD)/$(TARGET).elf
	avr-objcopy -O ihex -R .eeprom $< $@

size: $(BUILD)/$(TARGET).elf
	avr-size $<

ifeq ($(PROG),arduino)
  AVRDUDE = avrdude -c arduino -p m328p -P $(PORT) -b $(BAUD)
else
  AVRDUDE = avrdude -c $(PROG) -p m328p
endif

flash: $(BUILD)/$(TARGET).hex
	$(AVRDUDE) -U flash:w:$<:i

clean:
	rm -rf $(BUILD)

-include $(OBJ:.o=.d)
.PHONY: all size flash clean