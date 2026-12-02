#include "keyboard.h"
#include "io.h"

#define KEYBOARD_DATA_PORT 0x60

static const char scancode_ascii[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
  '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0,  'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/',   0,
  '*',   0, ' '
};

unsigned char keyboard_read_scan_code(void) {
    return inb(KEYBOARD_DATA_PORT);
}

char keyboard_scan_code_to_ascii(unsigned char scancode) {
    if (scancode < 128) {
        return scancode_ascii[scancode];
    }
    return 0;
}