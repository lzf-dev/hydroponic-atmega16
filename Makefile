# Hydroponics Controller - ATmega16 Makefile

# Project
TARGET = hydro-ctrl
BUILD_DIR = build

# MCU settings
MCU = atmega16
F_CPU = 16000000UL

# Programmer (USBasp)
PROGRAMMER = usbasp
PORT = usb

# Sources
SRC = \
	src/main.c \
	src/uart.c \
	src/adc.c \
	src/dht22.c \
	src/ds18b20.c \
	src/tds.c \
	src/relay.c \
	src/heater.c \
	src/eeprom_log.c \
	src/pid.c \
	src/debug.c

# Toolchain
CC = avr-gcc
OBJCOPY = avr-objcopy
OBJDUMP = avr-objdump
SIZE = avr-size
AVRDUDE = avrdude

# Compiler flags
CFLAGS = -mmcu=$(MCU) -DF_CPU=$(F_CPU)
CFLAGS += -Os -std=gnu99
CFLAGS += -Wall -Wextra -Wpedantic
CFLAGS += -ffunction-sections -fdata-sections
CFLAGS += -Iinc

# Linker flags
LDFLAGS = -mmcu=$(MCU)
LDFLAGS += -Wl,--gc-sections

# Object files
OBJ = $(addprefix $(BUILD_DIR)/,$(notdir $(SRC:.c=.o)))
vpath %.c $(sort $(dir $(SRC)))

# Default target
all: $(BUILD_DIR)/$(TARGET).hex size

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJ)
	$(CC) $(LDFLAGS) $^ -o $@

$(BUILD_DIR)/$(TARGET).hex: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

$(BUILD_DIR):
	mkdir -p $@

size: $(BUILD_DIR)/$(TARGET).elf
	@echo ""
	@$(SIZE) --mcu=$(MCU) -C $<

# Flash via USBasp
flash: $(BUILD_DIR)/$(TARGET).hex
	$(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) -P $(PORT) -U flash:w:$<:i

# Set fuses for 16MHz external crystal
fuses:
	$(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) -P $(PORT) \
		-U lfuse:w:0xff:m \
		-U hfuse:w:0xd9:m

# Read fuses
readfuses:
	$(AVRDUDE) -c $(PROGRAMMER) -p $(MCU) -P $(PORT) \
		-U lfuse:r:-:h -U hfuse:r:-:h

# Clean
clean:
	rm -rf $(BUILD_DIR)

# Disassembly
disasm: $(BUILD_DIR)/$(TARGET).elf
	$(OBJDUMP) -d $< > $(BUILD_DIR)/$(TARGET).lst

.PHONY: all clean flash fuses readfuses size disasm
