#include "interrupts.h"
#include "pic.h"
#include "io.h"
#include "framebuffer.h"
#include "keyboard.h"

#define INTERRUPTS_KEYBOARD 33
#define INPUT_BUFFER_SIZE 256

static u8int input_buffer[INPUT_BUFFER_SIZE];
static u32int buffer_head = 0;
static u32int buffer_tail = 0;

struct IDTDescriptor idt_descriptors[256];
struct IDT idt;

void default_interrupt_handler(void) {
    pic_acknowledge(32);
}

void interrupts_init_descriptor(s32int index, u32int address) {
    idt_descriptors[index].offset_low = (address & 0xFFFF);
    idt_descriptors[index].segment_selector = 0x08;
    idt_descriptors[index].reserved = 0x00;
    idt_descriptors[index].type_and_attr = 0x8E;
    idt_descriptors[index].offset_high = (address >> 16) & 0xFFFF;
}

void interrupts_install_idt(void) {
    for (int i = 0; i < 256; i++) {
        interrupts_init_descriptor(i, (u32int)default_interrupt_handler);
    }

    interrupts_init_descriptor(INTERRUPTS_KEYBOARD, (u32int)interrupt_handler_33);

    idt.address = (u32int)&idt_descriptors;
    idt.size = (sizeof(struct IDTDescriptor) * 256) - 1;

    load_idt((u32int)&idt);

    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);
    outb(0x21, 0xFD);
    outb(0xA1, 0xFF);
}

char getc(void) {
    if (buffer_head == buffer_tail) {
        return 0;
    }
    char c = input_buffer[buffer_tail];
    buffer_tail = (buffer_tail + 1) % INPUT_BUFFER_SIZE;
    return c;
}

void readline(char *buf, u32int max_size) {
    u32int count = 0;
    while (count < max_size - 1) {
        char c = getc();
        if (c == 0) continue;

        if (c == '\b') {
            if (count > 0) {
                count--;
                fb_backspace();
            }
        } else if (c == '\n') {
            fb_write_str("\n");
            break;
        } else {
            buf[count++] = c;
            char temp[2] = {c, '\0'};
            fb_write_str(temp);
        }
    }
    buf[count] = '\0';
}

void interrupt_handler(__attribute__((unused)) struct cpu_state cpu, u32int interrupt, __attribute__((unused)) struct stack_state stack) {
    if (interrupt == INTERRUPTS_KEYBOARD) {
        while (inb(0x64) & 1) {
            u8int scancode = keyboard_read_scan_code();
            u8int ascii = keyboard_scan_code_to_ascii(scancode);
            if (ascii != 0) {
                u32int next_head = (buffer_head + 1) % INPUT_BUFFER_SIZE;
                if (next_head != buffer_tail) {
                    input_buffer[buffer_head] = ascii;
                    buffer_head = next_head;
                }
            }
        }
        pic_acknowledge(interrupt);
    }
}