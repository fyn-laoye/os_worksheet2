#include "interrupts.h"
#include "pic.h"
#include "io.h"
#include "keyboard.h"
#include "framebuffer.h"

struct idt_entry {
    u16int base_low;
    u16int sel;
    u8int  always0;
    u8int  flags;
    u16int base_high;
} __attribute__((packed));

struct idt_ptr {
    u16int limit;
    u32int base;
} __attribute__((packed));

static struct idt_entry idt[256];
static struct idt_ptr idtp;

extern void load_idt(u32int);
extern void interrupt_handler_33(void);

#define KB_BUF_SIZE 256
static volatile char kb_buf[KB_BUF_SIZE];
static volatile int kb_head = 0;
static volatile int kb_tail = 0;

void interrupts_install_idt(void) {
    idtp.limit = (sizeof(struct idt_entry) * 256) - 1;
    idtp.base = (u32int)&idt;

    for (int i = 0; i < 256; i++) {
        idt[i].base_low = 0;
        idt[i].sel = 0;
        idt[i].always0 = 0;
        idt[i].flags = 0;
        idt[i].base_high = 0;
    }

    pic_remap(0x20, 0x28);

    u32int base = (u32int)interrupt_handler_33;
    idt[33].base_low = base & 0xFFFF;
    idt[33].sel = 0x08;
    idt[33].always0 = 0;
    idt[33].flags = 0x8E;
    idt[33].base_high = (base >> 16) & 0xFFFF;

    load_idt((u32int)&idtp);
}

void keyboard_handler(void) {
    u8int scancode = keyboard_read_scan_code();

    keyboard_update_shift(scancode);

    if (!(scancode & 0x80)) {
        char c = keyboard_scan_code_to_ascii(scancode);
        if (c != 0) {
            int next = (kb_head + 1) % KB_BUF_SIZE;
            if (next != kb_tail) {
                kb_buf[kb_head] = c;
                kb_head = next;
            }
        }
    }

    outb(0x20, 0x20);
}

void interrupt_handler(struct cpu_state cpu, u32int interrupt, struct stack_state stack) {
    (void)cpu;
    (void)interrupt;
    (void)stack;
}

char getc(void) {
    while (kb_head == kb_tail) {
        // Wait for IRQ1 hardware interrupt
    }
    char c = kb_buf[kb_tail];
    kb_tail = (kb_tail + 1) % KB_BUF_SIZE;
    return c;
}

void readline(char *buf, u32int max_size) {
    u32int idx = 0;
    while (idx < max_size - 1) {
        char c = getc();
        if (c == '\n') {
            fb_write_str("\n");
            break;
        } else if (c == '\b') {
            if (idx > 0) {
                idx--;
                fb_write_str("\b \b");
            }
        } else if (c >= 32 && c <= 126) {
            buf[idx++] = c;
            char str[2] = {c, '\0'};
            fb_write_str(str);
        }
    }
    buf[idx] = '\0';
}