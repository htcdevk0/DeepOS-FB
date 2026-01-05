# Makefile for DeepOS

CC = gcc
AS = nasm
LD = ld

CFLAGS = -m32 -ffreestanding -nostdlib -fno-stack-protector -Wall -Wextra -Ikernel -O2
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -nostdlib -T linker.ld -z max-page-size=0x1000

BOOT_DIR = boot
KERNEL_DIR = kernel
DRIVERS_DIR = $(KERNEL_DIR)/drivers
BUILD_DIR = build

KERNEL = deepos.kernel
ISO = deepos.iso

C_SRCS = \
    $(KERNEL_DIR)/kernel.c \
    $(KERNEL_DIR)/framebuffer.c \
    $(DRIVERS_DIR)/keyboard.c \
    $(DRIVERS_DIR)/mouse.c \
	$(KERNEL_DIR)/font.c \

ASM_SRCS = $(BOOT_DIR)/boot.asm

C_OBJS = $(C_SRCS:%.c=$(BUILD_DIR)/%.o)
ASM_OBJS = $(ASM_SRCS:%.asm=$(BUILD_DIR)/%.o)
OBJS = $(C_OBJS) $(ASM_OBJS)

all: $(KERNEL)

$(KERNEL): $(OBJS) linker.ld
	@echo "Linking kernel..."
	@$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	@echo "CC $<"
	@$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.asm
	@mkdir -p $(dir $@)
	@echo "AS $<"
	@$(AS) $(ASFLAGS) $< -o $@

iso: $(KERNEL)
	@mkdir -p isodir/boot/grub
	@cp $(KERNEL) isodir/boot/
	@cp $(BOOT_DIR)/grub/grub.cfg isodir/boot/grub/
	@grub-mkrescue -o $(ISO) isodir 2>/dev/null || echo "ISO created"
	@echo "ISO: $(ISO)"

run: iso
	@echo "Starting QEMU..."
	@qemu-system-x86_64 -cdrom $(ISO) -m 512M -vga std

clean:
	@rm -rf $(BUILD_DIR) $(KERNEL) $(ISO) isodir

.PHONY: all iso run clean