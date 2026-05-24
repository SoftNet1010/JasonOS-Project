#include "io.h"
#include <stdint.h>

// Define standard VGA text mode matrix dimensions
#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY (uint16_t*)0xB8000

// Set visual colors: 0x1 = Blue background, 0xE = Yellow text
#define BOOT_COLOR 0x1E 

// Global variable to keep track of where the next text character goes
static int cursor_x = 0;
static int cursor_y = 0;

// Updates the hardware cursor position blinking on your monitor screen
void update_hardware_cursor() {
    uint16_t position = (cursor_y * VGA_WIDTH) + cursor_x;

    // Send the high byte of the cursor position to VGA index register 14
    outb(0x3D4, 14);
    outb(0x3D5, (uint8_t)((position >> 8) & 0xFF));
    
    // Send the low byte of the cursor position to VGA index register 15
    outb(0x3D4, 15);
    outb(0x3D5, (uint8_t)(position & 0xFF));
}

// Clears the text terminal and paints it with the background color
void clear_screen() {
    for (int y = 0; y < VGA_HEIGHT; y++) {
        for (int x = 0; x < VGA_WIDTH; x++) {
            int index = (y * VGA_WIDTH) + x;
            // Write a space character ' ' with the chosen background color
            VGA_MEMORY[index] = (uint16_t)' ' | (uint16_t)(BOOT_COLOR << 8);
        }
    }
    cursor_x = 0;
    cursor_y = 0;
    update_hardware_cursor();
}

// Prints a single character onto the monitor grid
void print_char(char c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
    } else {
        int index = (cursor_y * VGA_WIDTH) + cursor_x;
        VGA_MEMORY[index] = (uint16_t)c | (uint16_t)(BOOT_COLOR << 8);
        cursor_x++;
    }

    // Wrap around text columns if they overflow the edge of the monitor screen
    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }

    update_hardware_cursor();
}

// Loops through a string sequence until it hits a null terminator
void print_string(const char* str) {
    for (int i = 0; str[i] != '\0'; i++) {
        print_char(str[i]);
    }
}

// The main boot loader application initialization execution loop
void kernel_main() {
    clear_screen();
    
    // Set a neat center layout positioning
    cursor_y = 11;
    cursor_x = 28;
    update_hardware_cursor();

    print_string("Welcome to JasonOS!");
    
    while(1) {
        // Infinite execution lock loop to prevent CPU shutdown
    }
}
