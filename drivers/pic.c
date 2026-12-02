#include "pic.h"
#include "io.h"

#define PIC1_COMMAND 0x20
#define PIC1_DATA    0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA    0xA1

void pic_remap(s32int offset1, s32int offset2) {
    // ICW1: Initialize PICs
    outb(PIC1_COMMAND, 0x11);
    outb(PIC2_COMMAND, 0x11);

    // ICW2: Vector offsets (0x20 = 32, 0x28 = 40)
    outb(PIC1_DATA, offset1);
    outb(PIC2_DATA, offset2);

    // ICW3: Cascading setup
    outb(PIC1_DATA, 0x04);
    outb(PIC2_DATA, 0x02);

    // ICW4: 8086 mode
    outb(PIC1_DATA, 0x01);
    outb(PIC2_DATA, 0x01);

    // Unmask IRQ1 (Keyboard bit 1 = 0 -> 0xFD)
    outb(PIC1_DATA, 0xFD);
    outb(PIC2_DATA, 0xFF);
}