#include "pic.h"
#include "io.h"

void pic_remap(s32int offset1, s32int offset2) {
    u8int a1 = inb(PIC_1_DATA_PORT);
    u8int a2 = inb(PIC_2_DATA_PORT);

    outb(PIC_1_COMMAND_PORT, 0x11);
    outb(PIC_2_COMMAND_PORT, 0x11);

    outb(PIC_1_DATA_PORT, offset1);
    outb(PIC_2_DATA_PORT, offset2);

    outb(PIC_1_DATA_PORT, 0x04);
    outb(PIC_2_DATA_PORT, 0x02);

    outb(PIC_1_DATA_PORT, 0x01);
    outb(PIC_2_DATA_PORT, 0x01);

    outb(PIC_1_DATA_PORT, a1);
    outb(PIC_2_DATA_PORT, a2);
}

void pic_acknowledge(u32int interrupt) {
    if (interrupt < PIC_1_OFFSET || interrupt > (PIC_2_OFFSET + 7)) {
        return;
    }
    if (interrupt >= PIC_2_OFFSET) {
        outb(PIC_2_COMMAND_PORT, PIC_ACKNOWLEDGE);
    }
    outb(PIC_1_COMMAND_PORT, PIC_ACKNOWLEDGE);
}