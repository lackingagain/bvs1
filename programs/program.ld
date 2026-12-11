/*
 * Provided scaffold: the linker script for tape programs.
 *
 * Every program is linked for the same fixed address, the start of the
 * OS's load region (image.h). _start comes first, so the entry offset is 0.
 * There is no stack here: the OS gives each process its stack.
 */

OUTPUT_ARCH(riscv)
ENTRY(_start)

MEMORY
{
    LOAD (rwx) : ORIGIN = 0x80400000, LENGTH = 1M
}

SECTIONS
{
    /* Each section ends on an 8-byte boundary, so the file content
       does too, and the bss follows it directly. */
    . = ORIGIN(LOAD);
    __load_start = .;

    .text : ALIGN(4)
    {
        KEEP(*(.text.init))
        *(.text .text.*)
    } > LOAD

    .rodata : ALIGN(8)
    {
        *(.rodata .rodata.*)
        *(.srodata .srodata.*)
        . = ALIGN(8);
    } > LOAD

    .data : ALIGN(8)
    {
        *(.data .data.*)
        *(.sdata .sdata.*)
        . = ALIGN(8);
    } > LOAD

    .bss (NOLOAD) : ALIGN(8)
    {
        __bss_start = .;
        *(.bss .bss.*)
        *(.sbss .sbss.*)
        *(COMMON)
    } > LOAD

    __load_end = .;

    /DISCARD/ : { *(.comment) *(.note*) *(.riscv.attributes) *(.eh_frame*) }
}
