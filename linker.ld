ENTRY(kernel_main)

SECTIONS
{
    /* The modern standard address where GRUB and multiboot loaders place kernels */
    . = 0x100000;

    .text : ALIGN(4K)
    {
        *(.text)
    }

    .rodata : ALIGN(4K)
    {
        *(.rodata*)
    }

    .data : ALIGN(4K)
    {
        *(.data)
    }

    .bss : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)
    }
}
