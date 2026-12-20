# Makefile для мик��ядерной RTOS (ESP32-C3, RISC-V rv32imc)

CROSS_COMPILE ?= riscv64-unknown-elf-
CC      := $(CROSS_COMPILE)gcc
OBJCOPY := $(CROSS_COMPILE)objcopy
SIZE    := $(CROSS_COMPILE)size

BUILD_DIR := build
TARGET    := $(BUILD_DIR)/rtos

# rv32imc = базовый RV32 + M (умножение) + C (сжатые инструкции)
# zicsr/zifencei — CSR и fence.i (нужны для csrw и т.п.)
ARCH_FLAGS := -march=rv32imc_zicsr_zifencei -mabi=ilp32
CFLAGS     := $(ARCH_FLAGS) -O2 -Wall -Wextra -nostdlib -ffreestanding -I.
ASFLAGS    := $(ARCH_FLAGS) -I.
LDFLAGS    := -T linker.ld -nostdlib -Wl,-Map=$(BUILD_DIR)/rtos.map

C_SRCS := boot.c scheduler.c syscall.c timer.c trap.c blink.c say.c uart.c
S_SRCS := boot.S swtch.S trapvec.S

C_OBJS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SRCS))
S_OBJS := $(patsubst %.S,$(BUILD_DIR)/%.o,$(S_SRCS))
OBJS   := $(C_OBJS) $(S_OBJS)

.PHONY: all clean size

all: $(TARGET).elf $(TARGET).bin

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.S | $(BUILD_DIR)
	$(CC) $(ASFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS) linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@ -lgcc

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

size: $(TARGET).elf
	$(SIZE) $<

clean:
	rm -rf $(BUILD_DIR)
