CC = gcc
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -Iinclude
AS = nasm
ASFLAGS = -f elf32
LD = ld
LDFLAGS = -m elf_i386 -T source/link.ld

OBJECTS = source/loader.o \
          source/kmain.o \
          drivers/framebuffer.o \
          drivers/io.o \
          drivers/interrupts.o \
          drivers/interrupt_asm.o \
          drivers/pic.o \
          drivers/keyboard.o \
          drivers/history.o \
          drivers/rawdata.o

ISO = os.iso

.PHONY: all run clean

all: iso/boot/kernel.elf $(ISO)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.asm
	$(AS) $(ASFLAGS) $< -o $@

iso/boot/kernel.elf: $(OBJECTS)
	@mkdir -p iso/boot
	$(LD) $(LDFLAGS) $(OBJECTS) -o iso/boot/kernel.elf

$(ISO): iso/boot/kernel.elf
	genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -boot-info-table -o $(ISO) iso
run: $(ISO)
	@pkill -u $$(whoami) -f "[q]emu-system-i386" || true
	qemu-system-i386 -display curses -monitor telnet::45555,server,nowait -serial null -boot d -cdrom $(ISO) -m 32
clean:
	rm -rf source/*.o drivers/*.o iso/boot/kernel.elf $(ISO) run