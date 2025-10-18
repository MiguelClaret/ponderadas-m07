TARGET     := os-image.img
BUILD      := build
SRC        := src
CC         := gcc
LD         := ld
NASM       := nasm
OBJCOPY    := objcopy

CFLAGS := -m32 -ffreestanding -fno-pic -fno-builtin -fno-stack-protector -nostdlib -nostartfiles -O2 -Wall -Wextra
LDFLAGS := -m elf_i386 -T $(SRC)/linker.ld

all: run

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/%.o: $(SRC)/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/kernel_entry.o: $(SRC)/kernel_entry.asm | $(BUILD)
	$(NASM) -f elf32 $(SRC)/kernel_entry.asm -o $@

$(BUILD)/isr_asm.o: $(SRC)/isr.asm | $(BUILD)
	$(NASM) -f elf32 $(SRC)/isr.asm -o $@

OBJS = $(BUILD)/kernel_entry.o $(BUILD)/isr_asm.o \
       $(BUILD)/kernel.o $(BUILD)/vga.o $(BUILD)/idt.o \
       $(BUILD)/pic.o $(BUILD)/keyboard.o $(BUILD)/game.o

$(BUILD)/kernel.elf: $(OBJS) $(SRC)/linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(BUILD)/kernel.bin: $(BUILD)/kernel.elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/boot.bin: $(SRC)/boot.asm $(BUILD)/kernel.bin | $(BUILD)
	@set -e; \
	SECTORS=$$(expr \( $$(wc -c < $(BUILD)/kernel.bin) + 511 \) / 512); \
	echo "Kernel size: $$(wc -c < $(BUILD)/kernel.bin) bytes, using $$SECTORS sectors"; \
	$(NASM) -f bin -D KERNEL_SECTORS=$$SECTORS $(SRC)/boot.asm -o $@

$(BUILD)/$(TARGET): $(BUILD)/boot.bin $(BUILD)/kernel.bin
	dd if=/dev/zero of=$@ bs=512 count=2880 status=none
	dd if=$(BUILD)/boot.bin   of=$@ conv=notrunc status=none
	dd if=$(BUILD)/kernel.bin of=$@ bs=512 seek=1 conv=notrunc status=none

run: $(BUILD)/$(TARGET)
	qemu-system-i386 -drive format=raw,file=$<,if=floppy

clean:
	rm -rf $(BUILD)
.PHONY: all run clean
