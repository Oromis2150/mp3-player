.DEFAULT_GOAL := all
.DELETE_ON_ERROR:

MCU := atmega328p
F_CPU := 16000000UL
CC := avr-gcc
OBJCOPY := avr-objcopy
SIZE := avr-size
AVRDUDE := avrdude
BAUD := 57600
# Each checkout can set PORT and bootloader BAUD in local.mk.
-include local.mk

CPPFLAGS += -Iinclude -DF_CPU=$(F_CPU)
CFLAGS += -mmcu=$(MCU) -std=c11 -Os -Wall -Wextra -MMD -MP
LDFLAGS += -mmcu=$(MCU)

SOURCES := src/LEDtest.c src/ports.c
OBJECTS := $(patsubst src/%.c,build/%.o,$(SOURCES))
DEPS := $(OBJECTS:.o=.d)
ELF := build/LEDtest.elf
HEX := build/LEDtest.hex
GENERATED := $(OBJECTS) $(DEPS) $(ELF) $(HEX)

# Use the native GNU Make executable (mingw32-make) on Windows.
ifeq ($(OS),Windows_NT)
SHELL := cmd.exe
.SHELLFLAGS := /c
endif

.PHONY: all size flash clean
all: $(HEX) size

build:
	mkdir build

build/%.o: src/%.c Makefile | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(ELF): $(OBJECTS)
	$(CC) $(LDFLAGS) $^ -o $@

$(HEX): $(ELF)
	$(OBJCOPY) -O ihex -R .eeprom $< $@

size: $(ELF)
	$(SIZE) $<

ifeq ($(strip $(PORT)),)
flash:
	$(error Set PORT in local.mk or on the command line, e.g. PORT=COM5 or PORT=/dev/ttyUSB0)
else
flash: $(HEX)
	$(AVRDUDE) $(AVRDUDE_FLAGS) -p m328p -c arduino -P "$(PORT)" -b $(BAUD) -D -U flash:w:$(HEX):i
endif

clean:
ifeq ($(OS),Windows_NT)
ifneq ($(wildcard $(GENERATED)),)
	del /q $(subst /,\,$(wildcard $(GENERATED)))
endif
else
	$(RM) $(GENERATED)
endif

-include $(DEPS)
