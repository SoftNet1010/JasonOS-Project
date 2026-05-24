#include "setup.h"

// Define a GDT with 3 entries: Null descriptor, Code segment, and Data segment
static GdtEntry gdt[3];
static GdtPointer gdt_ptr;

// External reference to your main kernel entry point found in kernel.c
extern void kernel_main(void);

// Configures a single segment descriptor inside the GDT array
static void set_gdt_gate(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
    gdt[num].base_low    = (base & 0xFFFF);
    gdt[num].base_middle = (base >> 16) & 0xFF;
    gdt[num].base_high   = (base >> 24) & 0xFF;

    gdt[num].limit_low   = (limit & 0xFFFF);
    gdt[num].granularity = (limit >> 16) & 0x0F;

    gdt[num].granularity |= gran & 0xF0;
    gdt[num].access      = access;
}

// Sets up a basic flat memory model (Access to all 4GB of RAM)
void init_gdt(void) {
    // 1. The mandatory Null Descriptor
    set_gdt_gate(0, 0, 0, 0, 0);

    // 2. Kernel Code Segment (Base=0, Limit=4GB, Read/Execute privilege)
    set_gdt_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF);

    // 3. Kernel Data Segment (Base=0, Limit=4GB, Read/Write privilege)
    set_gdt_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF);

    // Set the pointer information for the LGDT assembly instruction
    gdt_ptr.limit = (sizeof(GdtEntry) * 3) - 1;
    gdt_ptr.base  = (uint32_t)&gdt;

    // Load the GDT pointer into the CPU registry
    __asm__ volatile("lgdt %0" : : "m"(gdt_ptr));
}

// Flips the CPU control bit to activate 32-bit Protected Mode
void enter_protected_mode(void) {
    uint32_t cr0;

    // Read current CR0 control register, flip the Protection Enable bit (bit 0)
    __asm__ volatile("mov %%cr0, %0" : "=r"(cr0));
    cr0 |= 0x01; 
    __asm__ volatile("mov %0, %%cr0" : : "r"(cr0));

    // Perform a far jump to clear out the 16-bit prefetch queue 
    // and reload the CS (Code Segment) register with index 0x08
    __asm__ volatile(
        "ljmp $0x08, $.1\n\t"
        ".1:\n\t"
        "mov $0x10, %%ax\n\t"  // 0x10 points to our Data Segment entry
        "mov %%ax, %%ds\n\t"
        "mov %%ax, %%es\n\t"
        "mov %%ax, %%fs\n\t"
        "mov %%ax, %%gs\n\t"
        "mov %%ax, %%ss\n\t"
        : : : "ax"
    );
}

// The main orchestration entry point for the setup phase
void setup_main(void) {
    // Initialize the hardware GDT descriptors
    init_gdt();

    // Trigger the switch to 32-bit protected mode execution environment
    enter_protected_mode();

    // Hand over complete control to the primary C kernel
    kernel_main();

    // Halt if kernel ever drops out of execution
    while(1) {
        __asm__ volatile("hlt");
    }
}
