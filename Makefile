# toolchain
PREFIX = arm-none-eabi-
CC = $(PREFIX)gcc
OBJCOPY = $(PREFIX)objcopy
OBJDUMP = $(PREFIX)objdump
SIZE = $(PREFIX)size

# paths
BUILD_DIR = build
SRCS = $(wildcard startup/*.c drivers/*.c app/*.c)
OBJS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRCS))
DEPS = $(OBJS:.o=.d)

# flags
ARCH_FLAGS = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS = $(ARCH_FLAGS) -std=c11 -O2 -g3 -Wall -Wextra -Werror \
		 -ffunction-sections -fdata-sections -ffreestanding -MMD -MP \
		 -DSTM32F446xx -Ithird_party/CMSIS_6/Include \
		 -Ithird_party/cmsis-device-f4/Include -Idrivers -Iapp
LDFLAGS = $(ARCH_FLAGS) -nostdlib -T linker/stm32f446re.ld -Wl,--gc-sections \
		  -Wl,-Map=$(BUILD_DIR)/firmware.map
LDLIBS = -lgcc

# compilation rules
.PHONY: all flash clean

all: $(BUILD_DIR)/firmware.elf $(BUILD_DIR)/firmware.bin $(BUILD_DIR)/firmware.list

$(BUILD_DIR)/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/firmware.elf: $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@ $(LDLIBS)
	$(SIZE) $@

$(BUILD_DIR)/firmware.bin: $(BUILD_DIR)/firmware.elf
	$(OBJCOPY) -O binary $< $@

$(BUILD_DIR)/firmware.list: $(BUILD_DIR)/firmware.elf
	$(OBJDUMP) -d -S $< > $@

flash: $(BUILD_DIR)/firmware.elf
	openocd -f board/st_nucleo_f4.cfg -c "program $< verify reset exit"

clean:
	rm -rf $(BUILD_DIR) compile_commands.json .cache

-include $(DEPS)
