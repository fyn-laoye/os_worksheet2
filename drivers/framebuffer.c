#include "framebuffer.h"
#include "io.h"

#define FB_COMMAND_PORT 0x3D4
#define FB_DATA_PORT    0x3D5
#define FB_HIGH_BYTE_COMMAND 14
#define FB_LOW_BYTE_COMMAND  15

#define FB_WIDTH 80
#define FB_HEIGHT 25
#define FB_COLOR_GREEN_ON_BLACK 0x02

static char *fb = (char *) 0x000B8000;
static u16int cursor_x = 0;
static u16int cursor_y = 0;

void fb_move_cursor(u16int x, u16int y) {
    cursor_x = x;
    cursor_y = y;
    u16int pos = y * FB_WIDTH + x;
    outb(FB_COMMAND_PORT, FB_HIGH_BYTE_COMMAND);
    outb(FB_DATA_PORT, (pos >> 8) & 0x00FF);
    outb(FB_COMMAND_PORT, FB_LOW_BYTE_COMMAND);
    outb(FB_DATA_PORT, pos & 0x00FF);
}

void fb_clear(void) {
    for (int i = 0; i < FB_WIDTH * FB_HEIGHT * 2; i += 2) {
        fb[i] = ' ';
        fb[i + 1] = FB_COLOR_GREEN_ON_BLACK;
    }
    fb_move_cursor(0, 0);
}

/* Scroll the screen up by 1 row when row 25 is reached */
static void fb_scroll(void) {
    if (cursor_y >= FB_HEIGHT) {
        // Shift rows 1-24 up to rows 0-23
        for (int row = 1; row < FB_HEIGHT; row++) {
            for (int col = 0; col < FB_WIDTH; col++) {
                int src_idx = (row * FB_WIDTH + col) * 2;
                int dest_idx = ((row - 1) * FB_WIDTH + col) * 2;
                fb[dest_idx]     = fb[src_idx];
                fb[dest_idx + 1] = fb[src_idx + 1];
            }
        }

        // Clear the bottom row (row 24)
        for (int col = 0; col < FB_WIDTH; col++) {
            int idx = ((FB_HEIGHT - 1) * FB_WIDTH + col) * 2;
            fb[idx]     = ' ';
            fb[idx + 1] = FB_COLOR_GREEN_ON_BLACK;
        }

        // Set cursor to start of bottom row
        cursor_y = FB_HEIGHT - 1;
    }
}

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg) {
    fb[i] = c;
    fb[i + 1] = (bg << 4) | (fg & 0x0F);
}

void fb_write_str(const char *buf) {
    for (int i = 0; buf[i] != '\0'; i++) {
        if (buf[i] == '\n') {
            cursor_x = 0;
            cursor_y++;
        } else if (buf[i] == '\b') {
            if (cursor_x > 0) {
                cursor_x--;
            } else if (cursor_y > 0) {
                cursor_y--;
                cursor_x = FB_WIDTH - 1;
            }
            int idx = (cursor_y * FB_WIDTH + cursor_x) * 2;
            fb[idx] = ' ';
            fb[idx + 1] = FB_COLOR_GREEN_ON_BLACK;
        } else {
            int idx = (cursor_y * FB_WIDTH + cursor_x) * 2;
            fb[idx] = buf[i];
            fb[idx + 1] = FB_COLOR_GREEN_ON_BLACK;
            cursor_x++;
            if (cursor_x >= FB_WIDTH) {
                cursor_x = 0;
                cursor_y++;
            }
        }
        
        // Trigger scroll if we hit row 25
        fb_scroll();
    }
    fb_move_cursor(cursor_x, cursor_y);
}