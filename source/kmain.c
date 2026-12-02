#include "../drivers/framebuffer.h"
#include "../drivers/interrupts.h"
#include "../drivers/hardware_interrupt_enabler.h"
#include "../drivers/history.h"

extern char getc(void);
extern void readline(char *buf, u32int max_size);

int sum_of_three(int arg1, int arg2, int arg3) { return arg1 + arg2 + arg3; }
int calc_addition(int a, int b) { return a + b; }
int calc_average(int a, int b, int c) { return (a + b + c) / 3; }

void itoa(int num, char *str) {
    int i = 0;
    if (num == 0) { str[i++] = '0'; str[i] = '\0'; return; }
    char temp[16]; int t = 0;
    while (num > 0) { temp[t++] = (num % 10) + '0'; num /= 10; }
    while (t > 0) { str[i++] = temp[--t]; }
    str[i] = '\0';
}

int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) { s1++; s2++; }
    return *(unsigned char *)s1 - *(unsigned char *)s2;
}

void test_kernel_functionality(void) {
    char num_buf[16];
    fb_clear();
    fb_move_cursor(0, 0);

    fb_write_str("=========================================\n");
    fb_write_str("   Tiny OS - Task 2 & Task 3   \n");
    fb_write_str("=========================================\n\n");

    fb_write_str("[Task 2 Test] C Function Output:\n");
    fb_write_str("  sum_of_three(10, 20, 30) = "); itoa(sum_of_three(10, 20, 30), num_buf); fb_write_str(num_buf); fb_write_str("\n");
    fb_write_str("  calc_addition(15, 25)    = "); itoa(calc_addition(15, 25), num_buf); fb_write_str(num_buf); fb_write_str("\n");
    fb_write_str("  calc_average(10, 20, 30) = "); itoa(calc_average(10, 20, 30), num_buf); fb_write_str(num_buf); fb_write_str("\n\n");

    fb_write_str("[Task 3 Test] Moving cursor to Column 5, Row 12...\n");
    fb_move_cursor(5, 12);
    fb_write_str("-> Framebuffer 2D API Position Test Passed at (5, 12)!\n");
}

void kmain(void) {
    test_kernel_functionality();

    interrupts_install_idt();
    enable_hardware_interrupts();
    history_init();

    // Clear test output before entering shell loop to free up all 25 display rows
    fb_clear();
    fb_move_cursor(0, 0);

    fb_write_str("=========================================\n");
    fb_write_str("    Launching Interactive OS Shell...\n");
    fb_write_str("=========================================\n\n");

    char line_buf[128];

    while (1) {
        fb_write_str("myos> ");
        readline(line_buf, sizeof(line_buf));

        if (line_buf[0] == '\0') continue;

        history_add(line_buf);

        if (strcmp(line_buf, "help") == 0) {
            fb_write_str("Available commands:\n");
            fb_write_str("  help     - Display available commands\n");
            fb_write_str("  version  - Display OS version\n");
            fb_write_str("  history  - View recent terminal commands\n");
            fb_write_str("  test     - Re-run Task 2 & Task 3 kernel tests\n");
            fb_write_str("  clear    - Clear the terminal screen\n");
            fb_write_str("  shutdown - Prepare system for shutdown\n");
        } else if (strcmp(line_buf, "version") == 0) {
            fb_write_str("Tiny OS Version 1.0 (x86 Bare-Metal)\n");
        } else if (strcmp(line_buf, "history") == 0) {
            history_print();
        } else if (strcmp(line_buf, "test") == 0) {
            test_kernel_functionality();
        } else if (strcmp(line_buf, "clear") == 0) {
            fb_clear();
            fb_move_cursor(0, 0);
        } else if (strcmp(line_buf, "shutdown") == 0) {
            fb_write_str("System shutting down. Safe to turn off machine.\n");
            disable_hardware_interrupts();
            while (1) {
                __asm__ __volatile__("hlt");
            }
        } else {
            fb_write_str("Unknown command: ");
            fb_write_str(line_buf);
            fb_write_str("\nType 'help' for commands.\n");
        }
    }
}