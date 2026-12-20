CROSS_COMPILE ?= riscv64-unknown-elf-
CC      := $(CROSS_COMPILE)gcc
OBJCOPY := $(CROSS_COMPILE)objcopy
SIZE    := $(CROSS_COMPILE)size

BUILD_DIR := build
TARGET    := $(BUILD_DIR)/rtos

ARCH_FLAGS := -march=rv32imc_zicsr_zifencei -mabi=ilp32
CFLAGS     := $(ARCH_FLAGS) -O2 -Wall -Wextra -Wno-unused-parameter \
              -nostdlib -ffreestanding \
              -Iinclude -Iinclude/kernel -Iinclude/user
ASFLAGS    := $(ARCH_FLAGS) -Iinclude -Iinclude/kernel -Iinclude/user
LDFLAGS    := -T src/kernel/linker.ld -nostdlib -Wl,-Map=$(BUILD_DIR)/rtos.map

C_SRCS := src/boot.c \
          src/kernel/scheduler.c src/kernel/syscall.c \
          src/kernel/syscalls_impl.c \
          src/kernel/timer.c src/kernel/trap.c \
          src/user/blink.c src/user/say.c src/user/uart.c

S_SRCS := src/kernel/boot.S src/kernel/swtch.S src/kernel/trapvec.S

C_OBJS := $(patsubst src/%.c,$(BUILD_DIR)/%.o,$(C_SRCS))
S_OBJS := $(patsubst src/%.S,$(BUILD_DIR)/%.o,$(S_SRCS))
OBJS   := $(C_OBJS) $(S_OBJS)

.PHONY: all clean size

all: $(TARGET).elf $(TARGET).bin

$(BUILD_DIR)/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: src/%.S
	@mkdir -p $(dir $@)
	$(CC) $(ASFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS) src/kernel/linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJS) -o $@ -lgcc

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@

size: $(TARGET).elf
	$(SIZE) $<

clean:
	rm -rf $(BUILD_DIR)
