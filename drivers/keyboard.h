#ifndef KEYBOARD_H
#define KEYBOARD_H

unsigned char keyboard_read_scan_code(void);
char keyboard_scan_code_to_ascii(unsigned char scancode);
void keyboard_handler(void);

#endif
