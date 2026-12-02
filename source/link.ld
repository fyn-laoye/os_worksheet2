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