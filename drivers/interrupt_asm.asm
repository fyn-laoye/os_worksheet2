global enable_hardware_interrupts
global disable_hardware_interrupts
global interrupt_handler_33
global load_idt
global idt_load
extern keyboard_handler

section .text

enable_hardware_interrupts:
    sti
    ret

disable_hardware_interrupts:
    cli
    ret

load_idt:
idt_load:
    mov eax, [esp + 4]
    lidt [eax]
    ret

interrupt_handler_33:
    pusha
    call keyboard_handler
    popa
    iret
