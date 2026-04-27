ENTRY(start)

SECTIONS
{
    . = 1M;

    _kernel_start = .;

    .boot : { KEEP(*(.multiboot_header)) }
    .text : { *(.text) *(.text.*) }
    .data : { *(.data) *(.data.*) }
    .rodata : { *(.rodata) *(.rodata.*) }
    .bss : { *(.bss) *(.bss.*) *(COMMON) }

    _kernel_end = .;

    /DISCARD/ : { *(.eh_frame) *(.comment) }
}