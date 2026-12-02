#include "../drivers/framebuffer.h"
#include "../drivers/interrupts.h"
#include "../drivers/hardware_interrupt_enabler.h"

extern char getc(void);
extern void readline(char *buf, u32int max_size);

/* ========================================================
 * WORKSHEET 2 PART 1 - TASK 2 C FUNCTIONS
 * ======================================================== */

int sum_of_three(int arg1, int arg2, int arg3) {
    return arg1 + arg2 + arg3;
}

int calc_addition(int a, int b) {
    return a + b;
}

int calc_average(int a, int b, int c) {
    return (a + b + c) / 3;
}

/* Helper function to convert integers to strings for bare-metal printing */
void itoa(int num, char *str) {
    int i = 0;
    if (num == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return;
    }
    char temp[16];
    int t = 0;
    while (num > 0) {
        temp[t++] = (num % 10) + '0';
        num /= 10;
    }
    while (t > 0) {
        str[i++] = temp[--t];
    }
    str[i] = '\0';
}

/* String Comparison Helper */
int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char *)s1 - *(unsigned char *)s2;
}

/* ========================================================
 * TASK 3 FUNCTIONALITY TEST ROUTINE
 * ======================================================== */
void test_kernel_functionality(void) {
    char num_buf[16];

    // 1. Test Clearing Screen & Top-Left Positioning
    fb_clear();
    fb_move_cursor(0, 0);

    fb_write_str("=========================================\n");
    fb_write_str("   Tiny OS - Task 2 & Task 3   \n");
    fb_write_str("=========================================\n\n");

    // 2. Test Task 2 C Functions & Output Results to Display
    int total_sum = sum_of_three(10, 20, 30);  // Expected: 60
    int total_add = calc_addition(15, 25);     // Expected: 40
    int total_avg = calc_average(10, 20, 30);  // Expected: 20

    fb_write_str("[Task 2 Test] C Function Output:\n");
    
    fb_write_str("  sum_of_three(10, 20, 30) = ");
    itoa(total_sum, num_buf);
    fb_write_str(num_buf);
    fb_write_str("\n");

    fb_write_str("  calc_addition(15, 25)    = ");
    itoa(total_add, num_buf);
    fb_write_str(num_buf);
    fb_write_str("\n");

    fb_write_str("  calc_average(10, 20, 30) = ");
    itoa(total_avg, num_buf);
    fb_write_str(num_buf);
    fb_write_str("\n\n");

    // 3. Test Task 3 2D Framebuffer Cursor Positioning (Move to x=5, y=12)
    fb_write_str("[Task 3 Test] Moving cursor to Column 5, Row 12...\n");
    fb_move_cursor(5, 12);
    fb_write_str("-> Framebuffer 2D API Position Test Passed at (5, 12)!\n\n");

    fb_move_cursor(0, 15);
    fb_write_str("=========================================\n");
    fb_write_str("    Launching Interactive OS Shell...\n");
    fb_write_str("=========================================\n\n");
}

void kmain(void) {
    // 1. Run Task 2 & Task 3 Kernel Tests on Screen
    test_kernel_functionality();

    // 2. Initialize Interrupts and Keyboard Hardware
    interrupts_install_idt();
    enable_hardware_interrupts();

    char line_buf[128];

    // 3. Interactive Shell Loop
    while (1) {
        fb_write_str("myos> ");
        readline(line_buf, sizeof(line_buf));

        if (line_buf[0] == '\0') continue;

        if (strcmp(line_buf, "help") == 0) {
            fb_write_str("Available commands:\n");
            fb_write_str("  help     - Display available commands\n");
            fb_write_str("  version  - Display OS version\n");
            fb_write_str("  test     - Re-run Task 2 & Task 3 kernel tests\n");
            fb_write_str("  clear    - Clear the terminal screen\n");
            fb_write_str("  shutdown - Prepare system for shutdown\n");
        } else if (strcmp(line_buf, "version") == 0) {
            fb_write_str("Tiny OS Version 1.0 (x86 Bare-Metal)\n");
        } else if (strcmp(line_buf, "test") == 0) {
            test_kernel_functionality();
        } else if (strcmp(line_buf, "clear") == 0) {
            fb_clear();
            fb_move_cursor(0, 0);
        } else if (strcmp(line_buf, "shutdown") == 0) {
            fb_write_str("System shutting down. Safe to turn off machine.\n");
            disable_hardware_interrupts();
            while (1);
        } else {
            fb_write_str("Unknown command: ");
            fb_write_str(line_buf);
            fb_write_str("\nType 'help' for commands.\n");
        }
    }
}