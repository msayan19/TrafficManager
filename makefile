# Configuration
MCU       = atmega328p
F_CPU     = 16000000UL
TARGET    = firmware
SRC       = main.cpp
PORT      = /dev/ttyACM0
BAUD      = 115200
PROGRAMMER = arduino

# Toolchain commands
CC        = avr-g++
OBJCOPY   = avr-objcopy
AVRDUDE   = avrdude

# Compiler flags
CFLAGS    = -Os -DF_CPU=$(F_CPU) -mmcu=$(MCU) \
            -I./arduino-core/cores/arduino \
            -I./arduino-core/variants/standard \
            -Wall -Wextra

all: $(TARGET).hex

$(TARGET).elf: $(SRC)
	$(CC) $(CFLAGS) $< -o $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

flash: $(TARGET).hex
	$(AVRDUDE) -F -v -p$(MCU) -c$(PROGRAMMER) -P$(PORT) -b$(BAUD) -D -Uflash:w:$<:i

clean:
	rm -f $(TARGET).elf $(TARGET).hex

.PHONY: all flash clean