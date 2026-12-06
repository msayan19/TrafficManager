# Configuration
MCU       = atmega328p
F_CPU     = 16000000UL
TARGET    = firmware
SRC       = src/main.c
PORT      = /dev/ttyUSB0
BAUD      = 115200
PROGRAMMER = arduino

# Toolchain commands
CC        = avr-gcc
OBJCOPY   = avr-objcopy
AVRDUDE   = avrdude

# Compiler flags (removed Arduino core include paths since we are using native AVR headers)
CFLAGS    = -Os -DF_CPU=$(F_CPU) -mmcu=$(MCU) -Wall -Wextra -Iinclude

all: $(TARGET).hex

$(TARGET).elf: $(SRC)
	$(CC) $(CFLAGS) $< -o $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

flash: $(TARGET).hex
	$(AVRDUDE) -F -v -p$(MCU) -c$(PROGRAMMER) -P$(PORT) -b$(BAUD) -D -Uflash:w:$<:i

clean:
	rm -f $(TARGET).elf $(TARGET).hex

# Build with the test flag enabled
testbuild: CFLAGS += -DTEST_BUILD
testbuild: all

.PHONY: all flash clean