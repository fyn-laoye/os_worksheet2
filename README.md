**Student Name:** Fiyinfoluwa Laoye<br>
**Student ID:** 25024759<br>
**Module:** UFCFWK-15-2 Operating Systems<br>
**Collaborators:** None (Completed individually)<br>
**Architecture:** x86 (32-bit)<br>
**Toolchain:** NASM (Netwide Assembler), GCC (`-m32`), GNU Make

# Overview
This worksheet is about developing a Tiny Operating System that boots the
machine from scratch, which will require us to boot the machine via a boot loader, which occurs automatically with an OS already installed.

# Task 1 - Starting a Tiny OS (Linker Setup)

Starting an operating system from scratch means that it lacks many of the features we had available when working with NASM Assembly and C. Since there is no stack or C runtime environment available at boot time, we use Assembly to create the starting point for our kernel. We also added a Multiboot header containing specific values, including a magic number, which GRUB uses to recognise and load our kernel.

We used a linker script called `link.ld` to make sure our kernel starts loading at the 1 MB memory address (`0x00100000`). This is because the lower memory area is reserved for other important system processes and hardware, such as the BIOS, GRUB and memory-mapped I/O.

Finally, we used GRUB and its configuration file menu.lst, which tells GRUB where the kernel is located. We then used genisoimage to convert the files into a bootable ISO image called os.iso, which is then loaded into QEMU to run and test our operating system in the emulator.

## Code Snippet

### Multi-Header and Magic Number
```nasm
MAGIC_NUMBER equ 0x1BADB002     ; Multiboot magic number constant
FLAGS        equ 0x0            ; Multiboot flags
CHECKSUM     equ -MAGIC_NUMBER  ; Checksum

KERNEL_STACK_SIZE equ 4096      ; Reserve 4 KB space for C stack

section .text
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

loader:
    mov esp, kernel_stack + KERNEL_STACK_SIZE   ; Set stack pointer to top of stack space

    call kmain                                  ; Call C kmain function

.loop:
    jmp .loop                                   ; Loop forever after returning from C
```

### Linker Script Memory Allocation
```ld
ENTRY (loader)                  /* Execution entry point */

SECTIONS {
    . = 0x00100000;             /* Load kernel at 1 MB */

    .text ALIGN (0x1000) :      /* Align at 4 KB */
    {
        *(.text)
    }

    .rodata ALIGN (0x1000) :    /* Read-only data */
    {
        *(.rodata*)
    }

    .data ALIGN (0x1000) :      /* Initialized data */
    {
        *(.data)
    }

    .bss ALIGN (0x1000) :       /* Uninitialized data */
    {
        *(COMMON)
        *(.bss)
    }
}
```

## Screenshot
![Task 1 QEMU Output](./screenshots/task1qemu.png)

# TASK 2 - Calling C Functions from Assembly
In task 2, we implemented three functions and the kernel can now call C functions from Assembly code. `sum_of_three`, `addition`,`average` were the functions created to demonstrate how Assembly and C work together. And we cannot execute until we manually allocate space in RAM and initialize stack pointers.We then updated our Makefile to support the new file structure and modified loader.asm so that it could transfer control from Assembly to our C code. Which allows to combine language and test the C functions implemented are working correctly.

## Screenshot
![Task 2 QEMU Output](./screenshots/task2qemu.png)

## Code Snippet

### C Stack Allocation and Function Call
```nasm
KERNEL_STACK_SIZE equ 4096      ; Reserve 4 KB space for C stack

section .text
align 4
    dd MAGIC_NUMBER
    dd FLAGS
    dd CHECKSUM

loader:
    mov esp, kernel_stack + KERNEL_STACK_SIZE   ; Set stack pointer to top of stack space

    call kmain                                  ; Call C kmain function

.loop:
    jmp .loop                                   ; Loop forever after returning from C

section .bss
align 4
kernel_stack:
    resb KERNEL_STACK_SIZE                      ; Reserve 4096 bytes for stack
```

### Functions
```c
int sum_of_three(int arg1, int arg2, int arg3) {
    return arg1 + arg2 + arg3;
}

int calc_addition(int a, int b) {
    return a + b;
}

int calc_average(int a, int b, int c) {
    return (a + b + c) / 3;
}
```

# TASK 3 - Frame Buffer Display Driver
This task was mainly about implementing basic I/O (Input/Output) so that our operating system could display text and interact with the hardware. We started by implementing a framebuffer driver, which allows us to output text directly to the screen by writing data to a specific memory address, in this case, `0x000B8000`. We also implemented a function to move the cursor around the screen using `x` and `y` coordinates, allowing us to choose where text should appear. We used a mode called `Curses mode`, which displays the virtual machine's (QEMU) screen directly inside the terminal window using text characters instead of opening a separate graphical window.

## Screenshot
![Task 3 QEMU Output](./screenshots/task3qemu.png)

### Frame Buffer Header
```c
#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#define FB_BLACK         0
#define FB_GREEN         2
#define FB_WHITE         15

void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg);
void fb_move_cursor(unsigned short x, unsigned short y);
void fb_clear(void);
void fb_write_str(const char *str);

#endif
```

### 2D Positioning & Test Function
```c
void test_kernel_functionality(void) {
    // 1. Clear Screen & Reset Cursor
    fb_clear();
    fb_move_cursor(0, 0);

    fb_write_str("=========================================\n");
    fb_write_str("   Tiny OS - Task 2 & Task 3 Test  \n");
    fb_write_str("=========================================\n\n");

    // 2. Test 2D Cursor Positioning at Column 5, Row 12
    fb_write_str("[Task 3 Test] Moving cursor to Column 5, Row 12...\n");
    fb_move_cursor(5, 12);
    fb_write_str("-> Framebuffer 2D API Position Test Passed at (5, 12)!\n\n");
}
```

### QEMU Curses
```makefile
run: \$(ISO)
	qemu-system-i386 -display curses -monitor telnet::45454,server,nowait -serial mon:stdio -boot d -cdrom \$(ISO) -m 32 -d cpu -D logQ.txt
```

---

## PART 2

In Part 2, we implemented the code that allows the user to receive keyboard input and interact with the operating system. We implemented hardware interrupts, which basically mean that the CPU temporarily pauses what it is currently doing to handle an event that requires attention. We set up an IDT (Interrupt Descriptor Table), containing 256 entries to manage these interrupts and used the `lidt` instruction to load it. We also remapped the PIC so that hardware interrupts would not conflict with the CPU's built-in exceptions.

The process in simpler terms goes as follows. When a key is pressed, an electrical signal is sent to the Programmable Interrupt Controller (PIC). The PIC then forwards the signal to the CPU as Interrupt 33. The CPU pauses its current execution, checks the Interrupt Descriptor Table for entry 33 and jumps to our assembly wrapper. The assembly wrapper then saves the register state and calls the C handler, which reads the raw keyboard scan code, converts it into a character and stores it in a circular ring buffer.

Finally, we created a simple interactive shell called `myos>`which allows the user to enter commands such as `help`, `version`, `test`, `clear` and `shutdown`. We updated our `Makefile` to compile and link all the new assembly and C files into our kernel. At this point, we could boot the updated `os.iso` in QEMU Curses mode and test all the functionality.

## Screenshot
<!-- Add Part 2 screenshot path here -->

### IDT Gate Setup & PIC Remapping (interrupts.c)
```c
void interrupts_install_idt(void) {
    /* 1. Remap 8259 PIC so IRQs 0-15 use vectors 32-47 */
    pic_remap(0x20, 0x28);

    /* 2. Set up Keyboard Interrupt Gate (Vector 33) */
    idt_set_gate(33, (unsigned int)interrupt_handler_33, 0x08, 0x8E);

    /* 3. Load IDT pointer into CPU using lidt assembly instruction */
    idt_load((unsigned int)&idt_ptr);
}
```

### Keyboard Handler & Port I/O Read
```c
void keyboard_handler(void) {
    /* Read raw keyboard scan code from I/O Port 0x60 */
    unsigned char scancode = inb(0x60);

    /* Process keypress make-codes (scancode < 0x80) */
    if (scancode < 128) {
        char c = scancode_to_ascii[scancode];
        if (c != 0) {
            kb_buffer_write(c); /* Store in ring buffer */
        }
    }

    /* Send End of Interrupt (EOI) to Master PIC */
    outb(0x20, 0x20);
}
```

### Interactive Shell Command Loop
```c
/* Interactive Command Shell Loop */
while (1) {
    fb_write_str("myos> ");
    readline(line_buf, sizeof(line_buf));

    if (line_buf[0] == '\0') continue;

    if (strcmp(line_buf, "help") == 0) {
        fb_write_str("Available commands: help, version, test, clear, shutdown\n");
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
    }
}
```

-------------------

### Additional Features Implemented

#### Command History
- **History Buffer:** Stores recently entered shell commands in an in-memory history buffer (`history_init`, `history_add`, `history_print`).
- **Shell Integration:** Logs non-empty commands from the `myos>` prompt and displays them when running `history`.

Screenshot: ![Interactive shell and command history output](./screenshots/shell_history.png)

#### Automatic Vertical Scrolling
- **Screen Overflow Handling:** Added `fb_scroll()` in `drivers/framebuffer.c` to shift rows `1–24` up into rows `0–23` and clear row `24` when output reaches the bottom of the 80x25 VGA display.
- **Continuous Shell Output:** Keeps the `myos>` prompt and new input accessible without overflowing off the bottom of the screen.

Screenshot: ![Automatic vertical scrolling output](./screenshots/autoscroll_qemu.png)

#### Pre-Installed Calculator Prompts & `.rawdata` Storage
- **Pre-Installed Prompts:** I added five pre-installed prompts to provide different functionalities to the user: `Total points scored`, `Weekly study hours`, `Monthly budget remaining`, `Items per batch`, and `Average score / split total`. Instead of having to enter a prompt from scratch, the user selects one by entering its number. The prompts are stored in `preset_prompts` inside `drivers/rawdata.c` and accessed through `rawdata_print_presets()` and `rawdata_get_preset()`. When `calc` runs, `run_rawdata_calc()` in `source/kmain.c` first prints the numbered prompts via `rawdata_print_presets()` and reads the user's choice with `readline()`, using `rawdata_parse_numbers()` to validate the selection index.
- **Shift Key Modifier & Arithmetic Evaluation:** In the flow, the user next enters an operator (`+`, `-`, `*`, or `/`) and then two or more space-separated numbers via `readline()`. When Shift is held, `keyboard_update_shift()` updates the Shift state during keyboard input so shifted characters like `+` and `*` are translated properly. We also included input validation so that if fewer than two numbers are provided, the calculator rejects the entry with an error message rather than computing a result.
- **`.rawdata` Persistence:** <!-- Add your .rawdata storage / record notes here -->

Screenshot: ![Pre-installed calculator prompts and .rawdata output](./screenshots/calc_rawdata.png)

## Code Snippets

### Shift Key Tracking (`keyboard.c` & `interrupts.c`)
```c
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
```

### Pre-Installed Prompts & `.rawdata` Evaluation (`rawdata.c`)
```c
#define RAWDATA_PRESET_COUNT 5

static const char *preset_prompts[RAWDATA_PRESET_COUNT] = {
    "Total points scored",
    "Weekly study hours",
    "Monthly budget remaining",
    "Items per batch",
    "Average score / split total"
};

int rawdata_eval(char op, const int *nums, int count, int *out_result, const char **err_msg) {
    if (count < 2) {
        if (err_msg) *err_msg = "Please enter at least 2 numbers.\n";
        return 0;
    }

    if (op != '+' && op != '-' && op != '*' && op != '/') {
        if (err_msg) *err_msg = "Invalid operation. Use +, -, *, or /.\n";
        return 0;
    }

    int acc = nums[0];
    for (int i = 1; i < count; i++) {
        if (op == '+') {
            acc += nums[i];
        } else if (op == '-') {
            acc -= nums[i];
        } else if (op == '*') {
            acc *= nums[i];
        } else if (op == '/') {
            if (nums[i] == 0) {
                if (err_msg) *err_msg = "Error: Division by zero.\n";
                return 0;
            }
            acc /= nums[i];
        }
    }

    *out_result = acc;
    return 1;
}
```

### Calculator Flow (`kmain.c`)
```c
static void run_rawdata_calc(void) {
    char choice_buf[16];
    char op_buf[16];
    char nums_buf[128];
    int nums[RAWDATA_MAX_NUMBERS];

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

    fb_write_str("Enter operation (+, -, *, /): ");
    readline(op_buf, sizeof(op_buf));
    ...
}
```