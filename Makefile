# ==== Toolchain ====
CC      := i686-elf-gcc
AS      := nasm
LD      := i686-elf-gcc
GDB     := i686-elf-gdb

# ==== Directories ====
BUILD_DIR   := build
KERNEL_ELF  := $(BUILD_DIR)/kernel.elf
LINKER_SCRIPT := linker.ld

SRC_DIRS := kernel hal drivers
# "." lets sources #include with full project-relative paths, e.g.
# #include "hal/x86/ports.h" or "drivers/serial/serial.h" from anywhere.
INC_DIRS := . include

# ==== Sources ====
C_SRCS   := $(shell find $(SRC_DIRS) -name '*.c')
ASM_SRCS := $(shell find $(SRC_DIRS) -name '*.asm')

C_OBJS   := $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SRCS))
ASM_OBJS := $(patsubst %.asm,$(BUILD_DIR)/%.o,$(ASM_SRCS))
OBJS     := $(C_OBJS) $(ASM_OBJS)

DEPS     := $(C_OBJS:.o=.d)

# ==== Flags ====
INCLUDE_FLAGS := $(addprefix -I,$(INC_DIRS))

CFLAGS := -std=c17 \
          -ffreestanding \
          -fno-stack-protector \
          -fno-pic \
          -fno-pie \
          -m32 \
          -Wall -Wextra \
          -MMD -MP \
          $(INCLUDE_FLAGS)

ASFLAGS := -f elf32

LDFLAGS := -T $(LINKER_SCRIPT) \
           -ffreestanding \
           -O2 \
           -nostdlib \
           -m32 \
           -lgcc

# ==== Build mode ====
# `make DEBUG=1` for a debug build with symbols and no optimization
ifdef DEBUG
    CFLAGS += -g -O0 -DDEBUG
else
    CFLAGS += -O2
endif

# ==== Targets ====
.PHONY: all clean run debug iso

all: $(KERNEL_ELF)

$(KERNEL_ELF): $(OBJS) $(LINKER_SCRIPT)
	@echo "  LD      $@"
	@$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@echo "  CC      $<"
	@$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.asm
	@mkdir -p $(dir $@)
	@echo "  AS      $<"
	@$(AS) $(ASFLAGS) $< -o $@

iso: $(KERNEL_ELF)
	@./scripts/build-iso.sh

run: iso
	@./scripts/run-qemu.sh

debug: iso
	@./scripts/run_qemu.sh -s -S &
	@$(GDB) -ex "target remote localhost:3456" -ex "symbol-file $(KERNEL_ELF)"

clean:
	@echo "  CLEAN"
	@rm -rf $(BUILD_DIR)

-include $(DEPS)