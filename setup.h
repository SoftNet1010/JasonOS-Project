#ifndef SETUP_H
#define SETUP_H

#include <stdint.h>

// Structure for a single GDT entry (Segment Descriptor)
typedef struct {
    uint16_t limit_low;     // Lower 16 bits of the segment limit
    uint16_t base_low;      // Lower 16 bits of the base address
    uint8_t  base_middle;   // Middle 8 bits of the base address
    uint8_t  access;        // Access flags (determines privilege and type)
    uint8_t  granularity;   // Upper 4 bits of limit and scale flags
    uint8_t  base_high;     // Upper 8 bits of the base address
} __attribute__((packed)) GdtEntry;

// Special structure pointing to our GDT array that gets loaded into the CPU
typedef struct {
    uint16_t limit;         // Size of the GDT table minus 1
    uint32_t base;          // Flat linear address of the GDT array
} __attribute__((packed)) GdtPointer;

// Function Prototypes
void init_gdt(void);
void enter_protected_mode(void);
void setup_main(void);

#endif // SETUP_H
