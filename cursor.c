#include "cursor.h"
#include "vga.h"

// Current and previous position coordinates
static int current_x = 0;
static int current_y = 0;
static int saved_x = 0;
static int saved_y = 0;

// Memory buffer to back up screen pixels underneath the cursor shape boundary
static uint8_t background_buffer[CURSOR_WIDTH * CURSOR_HEIGHT];

// Classic arrow mouse cursor sprite map template
// 0 = Transparent, 1 = White Outline, 2 = Black Interior
static const uint8_t cursor_sprite[CURSOR_HEIGHT][CURSOR_WIDTH] = {
    {1, 1, 0, 0, 0, 0, 0, 0},
    {1, 2, 1, 0, 0, 0, 0, 0},
    {1, 2, 2, 1, 0, 0, 0, 0},
    {1, 2, 2, 2, 1, 0, 0, 0},
    {1, 2, 2, 2, 2, 1, 0, 0},
    {1, 2, 2, 2, 2, 2, 1, 0},
    {1, 2, 2, 2, 2, 2, 2, 1},
    {1, 2, 2, 2, 2, 1, 1, 1},
    {1, 2, 2, 1, 2, 1, 0, 0},
    {1, 2, 1, 0, 1, 2, 1, 0},
    {1, 1, 0, 0, 0, 1, 2, 1},
    {0, 0, 0, 0, 0, 0, 1, 1}
};

// Saves the raw pixels currently on screen where the cursor will be drawn
static void save_background(int x, int y) {
    for (int h = 0; h < CURSOR_HEIGHT; h++) {
        for (int w = 0; w < CURSOR_WIDTH; w++) {
            int target_x = x + w;
            int target_y = y + h;
            
            if (target_x < VGA_SCREEN_WIDTH && target_y < VGA_SCREEN_HEIGHT) {
                int screen_index = (target_y * VGA_SCREEN_WIDTH) + target_x;
                background_buffer[(h * CURSOR_WIDTH) + w] = VGA_GRAPHICS_MEM[screen_index];
            }
        }
    }
}

// Restores original pixels back to the screen screen grid to erase the old cursor pointer
static void restore_background(int x, int y) {
    for (int h = 0; h < CURSOR_HEIGHT; h++) {
        for (int w = 0; w < CURSOR_WIDTH; w++) {
            int target_x = x + w;
            int target_y = y + h;
            
            if (target_x < VGA_SCREEN_WIDTH && target_y < VGA_SCREEN_HEIGHT) {
                uint8_t original_color = background_buffer[(h * CURSOR_WIDTH) + w];
                vga_draw_pixel(target_x, target_y, original_color);
            }
        }
    }
}

// Renders the arrow shape transparency map onto the display matrix
static void draw_cursor_sprite(int x, int y) {
    for (int h = 0; h < CURSOR_HEIGHT; h++) {
        for (int w = 0; w < CURSOR_WIDTH; w++) {
            uint8_t pixel_type = cursor_sprite[h][w];
            
            if (pixel_type == 1) {
                vga_draw_pixel(x + w, y + h, VGA_COLOR_WHITE);
            } else if (pixel_type == 2) {
                vga_draw_pixel(x + w, y + h, VGA_COLOR_BLACK);
            }
            // 0 values are ignored, leaving the original background intact
        }
    }
}

// Initialize coordinates and capture initial background state
void cursor_init(int start_x, int start_y) {
    current_x = start_x;
    current_y = start_y;
    saved_x = start_x;
    saved_y = start_y;
    
    save_background(current_x, current_y);
    draw_cursor_sprite(current_x, current_y);
}

// Updates positions cleanly by erasing old tracks before drawing the new frame position
void cursor_move(int new_x, int new_y) {
    // Keep pointer coordinates constrained inside our 320x200 limits
    if (new_x < 0) new_x = 0;
    if (new_y < 0) new_y = 0;
    if (new_x >= VGA_SCREEN_WIDTH)  new_x = VGA_SCREEN_WIDTH - 1;
    if (new_y >= VGA_SCREEN_HEIGHT) new_y = VGA_SCREEN_HEIGHT - 1;

    restore_background(saved_x, saved_y);
    
    current_x = new_x;
    current_y = new_y;
    saved_x = new_x;
    saved_y = new_y;
    
    save_background(current_x, current_y);
    draw_cursor_sprite(current_x, current_y);
}

// Forces a redraw of the cursor image if underlying background windows update content
void cursor_refresh(void) {
    save_background(current_x, current_y);
    draw_cursor_sprite(current_x, current_y);
}
