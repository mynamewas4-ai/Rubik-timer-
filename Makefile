
# Toolchain configuration, modify on your path
AVR_TOOLCHAIN := D:/software/installed/avr8-gnu-toolchain-4.0.0.52-win32.any.x86_64/avr8-gnu-toolchain-win32_x86_64/bin
MAKE_DIR     := D:/software/installed/make/GnuWin32/bin

# Toolchain commands
CC      := "$(AVR_TOOLCHAIN)/avr-gcc.exe"
OBJCOPY := "$(AVR_TOOLCHAIN)/avr-objcopy.exe"
OBJDUMP := "$(AVR_TOOLCHAIN)/avr-objdump.exe"
SIZE    := "$(AVR_TOOLCHAIN)/avr-size.exe"

# Project configuration
MCU      := atmega328p
TARGET   := RubikTimer
BUILD    := Debug


CPPFLAGS := -DDEBUG \
            -Iapplication \
            -Icommon \
            -Idrivers

CFLAGS   := -mmcu=$(MCU) \
            -std=gnu99 \
            -funsigned-char \
            -funsigned-bitfields \
            -Og \
            -ffunction-sections \
            -fdata-sections \
            -fpack-struct \
            -fshort-enums \
            -g2 \
            -Wall \
            -MMD \
            -MP

LDFLAGS  := -mmcu=$(MCU) \
            -Wl,-Map=$(BUILD)/$(TARGET).map \
            -Wl,--gc-sections

LDLIBS   := -lm

SRC := main.c \
       application/display.c \
       application/ticktime.c \
       application/fsm_rt_implement.c \
       application/fsm_rt_input.c \
       common/init.c \
       drivers/gpio.c \
       drivers/shiftRegister.c \
       drivers/spi.c \
       drivers/timer0.c \
       drivers/timer1.c

       
OBJ := $(addprefix $(BUILD)/,$(SRC:.c=.o))
DEP := $(OBJ:.o=.d)

.PHONY: all clean size

all: $(BUILD)/$(TARGET).hex

$(BUILD):
	if not exist "$(BUILD)" mkdir "$(BUILD)"

$(BUILD)/$(TARGET).elf: $(OBJ) | $(BUILD)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@
	$(SIZE) $@

$(BUILD)/%.o: %.c | $(BUILD)
	@if not exist "$(subst /,\,$(dir $@))" mkdir "$(subst /,\,$(dir $@))"
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(BUILD)/$(TARGET).hex: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom -R .fuse -R .lock -R .signature -R .user_signatures $< $@

$(BUILD)/$(TARGET).lss: $(BUILD)/$(TARGET).elf
	$(OBJDUMP) -h -S $< > $@

size: $(BUILD)/$(TARGET).elf
	$(SIZE) $<

clean:
	@if exist "$(BUILD)" rmdir /s /q "$(BUILD)"

-include $(DEP)
