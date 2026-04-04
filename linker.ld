ENTRY(main)
OUTPUT_FORMAT(binary)

SECTIONS
{
    . = 0x7e00;

    .text : {
        *(.entry)
        *(.text*)
    }

    .data : { *(.data*) }
    .rodata : { *(.rodata*) }
    .bss : { *(.bss*) }
}