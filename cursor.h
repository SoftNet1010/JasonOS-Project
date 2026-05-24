#ifndef CURSOR_H
#define CURSOR_H

#include <stdint.h>

// Cursor shape dimensions
#define CURSOR_WIDTH  8
#define CURSOR_HEIGHT 12

// Core configuration and position tracking functions
void cursor_init(int start_x, int start_y);
void cursor_move(int new_x, int new_y);
void cursor_refresh(void);

// External graphics routines required from your vga.h module
extern void vga_draw_pixel(int x, int y, uint8_t color_index);
extern uint8_t* const VGA_GRAPHICS_MEM;

#endif
