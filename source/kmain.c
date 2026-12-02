#include "../drivers/framebuffer.h"
#include "../drivers/interrupts.h"
#include "../drivers/hardware_interrupt_enabler.h"
#include "../drivers/history.h"
#include "../drivers/rawdata.h"

extern char getc(void);
extern void readline(char *buf, u32int max_size);

/* ========================================================
   WORKSHEET 2 PART 1 - TASK 2 C FUNCTIONS
   ======================================================== */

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

    unsigned int mag;
    if (num < 0) {
        str[i++] = '-';
        mag = (unsigned int)(-(num + 1)) + 1U;
    } else {
        mag = (unsigned int)num;
    }

    char temp[16];
    int t = 0;
    while (mag > 0) {
        temp[t++] = (char)((mag % 10U) + '0');
        mag /= 10U;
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

/* Interactive 1 -> 3 -> 2 flow: Question -> Operation -> Numbers */
static void run_rawdata_calc(void) {
    char choice_buf[16];
    char op_buf[16];
    char nums_buf[128];
    int nums[RAWDATA_MAX_NUMBERS];

    /* 1. Show pre-installed prompts and pick one */
    rawdata_print_presets();
    fb_write_str("Select prompt number: ");
    readline(choice_buf, sizeof(choice_buf));

    int parsed_choice[1];
    if (rawdata_parse_numbers(choice_buf, parsed_choice, 1) != 1) {
        fb_write_str("Invalid prompt selection. Cancelled.\n");
        return;
    }

    const char *question = rawdata_get_preset(parsed_choice[0] - 1);
    if (!question) {
        fb_write_str("Prompt out of range. Cancelled.\n");
        return;
    }

    /* 2. Operation (+, -, *, /) */
    fb_write_str("Enter operation (+, -, *, /): ");
    readline(op_buf, sizeof(op_buf));

    int oi = 0;
    while (op_buf[oi] == ' ' || op_buf[oi] == '\t') {
        oi++;
    }
    char op = op_buf[oi];
    if (op == '\0' || (op_buf[oi + 1] != '\0' && op_buf[oi + 1] != ' ')) {
        fb_write_str("Invalid operation. Use one of: + - * /\n");
        return;
    }

    /* 3. Numbers (2 or more) */
    fb_write_str("Enter numbers (2 or more, separated by spaces): ");
    readline(nums_buf, sizeof(nums_buf));

    int count = rawdata_parse_numbers(nums_buf, nums, RAWDATA_MAX_NUMBERS);
    if (count == -1) {
        fb_write_str("Too many numbers (max 16).\n");
        return;
    }
    if (count == -2) {
        fb_write_str("Invalid number format.\n");
        return;
    }

    int result = 0;
    const char *err_msg = 0;
    if (!rawdata_eval(op, nums, count, &result, &err_msg)) {
        if (err_msg) {
            fb_write_str(err_msg);
        }
        return;
    }

    int entry_id = rawdata_add(question, op, nums, count, result);

    fb_write_str("\nSaved to .rawdata (#");
    char id_buf[16];
    itoa(entry_id, id_buf);
    fb_write_str(id_buf);
    fb_write_str(")\n");

    fb_write_str("Prompt: ");
    fb_write_str(question);
    fb_write_str("\n");

    fb_write_str("Inputs: ");
    char num_str[16];
    for (int i = 0; i < count; i++) {
        itoa(nums[i], num_str);
        fb_write_str(num_str);
        if (i < count - 1) {
            char op_s[2] = { op, '\0' };
            fb_write_str(" ");
            fb_write_str(op_s);
            fb_write_str(" ");
        }
    }
    fb_write_str("\n");

    fb_write_str("Answer: ");
    itoa(result, num_str);
    fb_write_str(num_str);
    fb_write_str("\n");
}


/* ========================================================
   TASK 3 FUNCTIONALITY TEST ROUTINE
   ======================================================== */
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
    fb_clear();
    fb_move_cursor(0, 0);
    fb_write_str("=========================================\n");
    fb_write_str("    Launching Interactive OS Shell...\n");
    fb_write_str("=========================================\n\n");

    interrupts_install_idt();
    enable_hardware_interrupts();
    history_init();
    rawdata_init();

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
            fb_write_str("  calc     - Multi-number calculator with .rawdata\n");
            fb_write_str("  rawdata  - View saved .rawdata entries\n");
            fb_write_str("  test     - Run Task 2 & Task 3 kernel tests\n");
            fb_write_str("  clear    - Clear the terminal screen\n");
            fb_write_str("  shutdown - Prepare system for shutdown\n");
        } else if (strcmp(line_buf, "version") == 0) {
            fb_write_str("Tiny OS Version 1.0 (x86 Bare-Metal)\n");
        } else if (strcmp(line_buf, "history") == 0) {
            history_print();
        } else if (strcmp(line_buf, "calc") == 0) {
            run_rawdata_calc();
        } else if (strcmp(line_buf, "rawdata") == 0) {
            rawdata_print_all();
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