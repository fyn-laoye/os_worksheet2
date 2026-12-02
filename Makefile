CC = gcc
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector -ffreestanding -Wall -Wextra -I. -Idrivers
NASM = nasm
NASMFLAGS = -f elf32
LD = ld
LDFLAGS = -m elf_i386 -T source/link.ld

KERNEL = iso/boot/kernel.elf
ISO = os.iso

OBJECTS = source/loader.o \
          source/kmain.o \
          drivers/io.o \
          drivers/framebuffer.o \
          drivers/hardware_interrupt_enabler.o \
          drivers/interrupt_asm.o \
          drivers/interrupt_handlers.o \
          drivers/interrupts.o \
          drivers/keyboard.o \
          drivers/pic.o

all: $(ISO)

source/%.o: source/%.asm
	$(NASM) $(NASMFLAGS) $< -o $@

drivers/%.o: drivers/%.s
	$(NASM) $(NASMFLAGS) $< -o $@

drivers/%.o: drivers/%.c
	$(CC) $(CFLAGS) -c $< -o $@

source/%.o: source/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(KERNEL): $(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) -o $@

$(ISO): $(KERNEL)
	genisoimage -R \
		-b boot/grub/stage2_eltorito \
		-no-emul-boot \
		-boot-load-size 4 \
		-A os \
		-input-charset utf8 \
		-quiet \
		-boot-info-table \
		-o $(ISO) \
		iso

run: $(ISO)
	qemu-system-i386 -display curses -monitor telnet::45454,server,nowait -serial mon:stdio -boot d -cdrom $(ISO) -m 32 -d cpu -D logQ.txt

clean:
	rm -f source/*.o drivers/*.o $(KERNEL) $(ISO) logQ.txt

.PHONY: all run clean