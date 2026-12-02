#include "framebuffer.h"

static char *fb = (char *) 0x000B8000;

#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT    0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND  15

static unsigned short cursor_x = 0;
static unsigned short cursor_y = 0;
static unsigned char current_fg = FB_GREEN;
static unsigned char current_bg = FB_BLACK;

extern void outb(unsigned short port, unsigned char data);

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg) {
    fb[i * 2] = c;
    fb[i * 2 + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}

void fb_move_cursor(unsigned short x, unsigned short y) {
    cursor_x = x;
    cursor_y = y;
    unsigned short pos = (y * 80) + x;

    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, (pos >> 8) & 0xFF);
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, pos & 0xFF);
}

void fb_clear(void) {
    for (int i = 0; i < 80 * 25; i++) {
        fb_write_cell(i, ' ', current_fg, current_bg);
    }
    fb_move_cursor(0, 0);
}

void fb_write_str(const char *str) {
    while (*str) {
        if (*str == '\n') {
            cursor_x = 0;
            cursor_y++;
        } else {
            unsigned int index = (cursor_y * 80) + cursor_x;
            fb_write_cell(index, *str, current_fg, current_bg);
            cursor_x++;
            if (cursor_x >= 80) {
                cursor_x = 0;
                cursor_y++;
            }
        }
        str++;
    }
    fb_move_cursor(cursor_x, cursor_y);
}

void fb_write_int(int num) {
    if (num == 0) {
        fb_write_str("0");
        return;
    }
    char buf[16];
    int i = 0;
    int is_neg = 0;

    if (num < 0) {
        is_neg = 1;
        num = -num;
    }
    while (num > 0) {
        buf[i++] = (num % 10) + '0';
        num /= 10;
    }
    if (is_neg) buf[i++] = '-';

    for (int j = 0; j < i / 2; j++) {
        char tmp = buf[j];
        buf[j] = buf[i - 1 - j];
        buf[i - 1 - j] = tmp;
    }
    buf[i] = '\0';
    fb_write_str(buf);
}

void fb_backspace(void) {
    if (cursor_x > 0) {
        cursor_x--;
    } else if (cursor_y > 0) {
        cursor_y--;
        cursor_x = 79;
    }
    unsigned int index = (cursor_y * 80) + cursor_x;
    fb_write_cell(index, ' ', FB_GREEN, FB_BLACK);
    fb_move_cursor(cursor_x, cursor_y);
}