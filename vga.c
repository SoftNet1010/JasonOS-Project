#include "vga.h"

// Hardware registers for the VGA Sequencer and Cathode Ray Tube Controller (CRTC)
#define VGA_NUM_REGISTERS 51

// Array containing raw register sequences to switch the card into 320x200 256-color graphics mode
static const uint8_t mode_13h_register_dump[VGA_NUM_REGISTERS] = {
    /* MISC Output Register */
    0x63,
    /* SEQuencer Registers (0x3C4 index, 0x3C5 data) */
    0x03, 0x01, 0x0F, 0x00, 0x0E,
    /* CRTC Registers (0x3D4 index, 0x3D5 data) */
    0x5F, 0x4F, 0x50, 0x82, 0x54, 0x80, 0xBF, 0x1F,
    0x00, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x9C, 0x0E, 0x8F, 0x28, 0x40, 0x96, 0xB9, 0xA3,
    0xFF,
    /* GRaphics Controller Registers (0x3CE index, 0x3CF data) */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x05, 0x0F,
    0xFF,
    /* ATribute Controller Registers (0x3C0 index/data) */
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x41, 0x00, 0x0F, 0x00, 0x00
};

// Swaps the physical computer card configuration into linear graphics Mode 13h
void vga_enter_mode13h(void) {
    int i;

    // 1. Write Miscellaneous Output Register
    outb(0x3C2, mode_13h_register_dump[0]);

    // 2. Write Sequencer Registers
    for (i = 0; i < 5; i++) {
        outb(0x3C4, i);
        outb(0x3C5, mode_13h_register_dump[1 + i]);
    }

    // 3. Unprotect CRTC registers (clear bit 7 of index 0x11)
    outb(0x3D4, 0x11);
    outb(0x3D5, mode_13h_register_dump[1 + 0x11] & 0x7F);

    // 4. Write CRTC Controllers
    for (i = 0; i < 25; i++) {
        outb(0x3D4, i);
        outb(0x3D5, mode_13h_register_dump[6 + i]);
    }

    // 5. Write Graphics Controller Setup
    for (i = 0; i < 9; i++) {
        outb(0x3C0 + 14, i); // 0x3CE
        outb(0x3C0 + 15, mode_13h_register_dump[31 + i]); // 0x3CF
    }

    // 6. Write Attribute Controller Setup
    for (i = 0; i < 21; i++) {
        (void)inb(0x3DA); // Reset Attribute flip-flop state register
        outb(0x3C0, i);
        outb(0x3C0, mode_13h_register_dump[40 + i]);
    }

    // 7. Re-enable video generation array
    outb(0x3C0, 0x20);
}

// Paints the entire screen canvas with a solid target color index
void vga_clear_screen(uint8_t color_index) {
    for (int i = 0; i < VGA_SCREEN_WIDTH * VGA_SCREEN_HEIGHT; i++) {
        VGA_GRAPHICS_MEM[i] = color_index;
    }
}

// Plots a pixel at specific (X, Y) coordinates using linear screen math [1]
void vga_draw_pixel(int x, int y, uint8_t color_index) {
    // Boundary overflow safety barrier protection
    if (x >= 0 && x < VGA_SCREEN_WIDTH && y >= 0 && y < VGA_SCREEN_HEIGHT) {
        // Equation for Mode 13h memory offset position: (Y * Width) + X [1]
        VGA_GRAPHICS_MEM[(y * VGA_SCREEN_WIDTH) + x] = color_index;
    }
}

// Draws a solid filled block, ideal for progress gauges or custom buttons
void vga_draw_rectangle(int x, int y, int width, int height, uint8_t color_index) {
    for (int h = 0; h < height; h++) {
        for (int w = 0; w < width; w++) {
            vga_draw_pixel(x + w, y + h, color_index);
        }
    }
}
