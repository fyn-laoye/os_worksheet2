#ifndef KEYBOARD_H
#define KEYBOARD_H

unsigned char keyboard_read_scan_code(void);
void keyboard_update_shift(unsigned char scancode);
char keyboard_scan_code_to_ascii(unsigned char scancode);

#endif