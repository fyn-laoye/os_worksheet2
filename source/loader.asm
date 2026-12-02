global loader                   ; Entry symbol for ELF linker
extern kmain                    ; Declarations for C main function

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

section .bss
align 4
kernel_stack:
    resb KERNEL_STACK_SIZE                      ; Reserve 4096 bytes for stack