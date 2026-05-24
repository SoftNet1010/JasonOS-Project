#ifndef VGA_H
#define VGA_H

#include <stdint.h>

// Standard VGA Mode 13h grid constants
#define VGA_SCREEN_WIDTH  320
#define VGA_SCREEN_HEIGHT 200
#define VGA_GRAPHICS_MEM  ((uint8_t*)0xA0000) // Physical start of graphics memory array [1]

// Some default 8-bit VGA color index palette maps
#define VGA_COLOR_BLACK       0
#define VGA_COLOR_BLUE        1
#define VGA_COLOR_GREEN       2
#define VGA_COLOR_CYAN        3
#define VGA_COLOR_RED         4
#define VGA_COLOR_MAGENTA     5
#define VGA_COLOR_BROWN       6
#define VGA_COLOR_LIGHT_GRAY  7
#define VGA_COLOR_DARK_GRAY   8
#define VGA_COLOR_LIGHT_BLUE  9
#define VGA_COLOR_WHITE       15

// Graphic driver configuration and primitive geometric functions
void vga_enter_mode13h(void);
void vga_clear_screen(uint8_t color_index);
void vga_draw_pixel(int x, int y, uint8_t color_index);
void vga_draw_rectangle(int x, int y, int width, int height, uint8_t color_index);

// External low-level port function requirements from io.h
extern void outb(uint16_t port, uint8_t val);

#endif
