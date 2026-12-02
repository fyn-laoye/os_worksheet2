#include "keyboard.h"
#include "io.h"

#define KEYBOARD_DATA_PORT 0x60

static int shift_down = 0;

static const char scancode_ascii[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0, ' '
};

/* Shifted scan code map so '+' (Shift + '=') and '*' (Shift + '8') work for arithmetic operations */
static const char kbd_shift_map[128] = {
    0,  27, '!', '@', '#', '$', '%', '^', '&', '*', '(', ')', '_', '+', '\b',
    '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n',
    0, 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '"', '~',
    0, '|', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', '<', '>', '?', 0,
    '*', 0, ' '
};

unsigned char keyboard_read_scan_code(void) {
    return inb(KEYBOARD_DATA_PORT);
}

/* Track Left/Right Shift press (0x2A, 0x36) and release (0xAA, 0xB6) */
void keyboard_update_shift(unsigned char scancode) {
    if (scancode == 0x2A || scancode == 0x36) {
        shift_down = 1;
    } else if (scancode == 0xAA || scancode == 0xB6) {
        shift_down = 0;
    }
}

char keyboard_scan_code_to_ascii(unsigned char scancode) {
    if (scancode < 128) {
        return shift_down ? kbd_shift_map[scancode] : scancode_ascii[scancode];
    }
    return 0;
}