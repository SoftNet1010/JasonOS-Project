#include <stdint.h>

// --- VGA VIDEO DEFINITIONS ---
#define VIDEO_MEMORY   (uint16_t*)0xB8000
#define SCREEN_WIDTH   80
#define SCREEN_HEIGHT  25
#define COLOR_DEFAULT  0x07 // White text, Black background
#define COLOR_SELECT   0x1F // Bright White text, Blue background

// --- FILE SYSTEM DEFINITIONS ---
#define FILE_NAME_LEN  4
#define SECTOR_SIZE    512

typedef struct {
    char name[FILE_NAME_LEN];
    uint8_t start_sector;
    uint8_t sector_count;
    uint8_t padding[10];
} __attribute__((packed)) FileEntry;

// --- HARDWARE ABSTRACTION (I/O Ports) ---
static inline uint8_t inb(uint16_t port) {
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

// --- GLOBAL VARIABLES ---
static uint16_t* vga_buffer = VIDEO_MEMORY;
static int current_selection = 0;

// Mock file system table located in memory (Assuming bootloader loaded it)
// In a real OS, you would populate this by reading Sector 0 via an IDE/ATA driver
static FileEntry fs_table[2] = {
    { .name = "OS_A", .start_sector = 1, .sector_count = 1 },
    { .name = "OS_B", .start_sector = 2, .sector_count = 1 }
};

// --- CUSTOM HELPER FUNCTIONS ---
int strncmp(const char* s1, const char* s2, int n) {
    for (int i = 0; i < n; i++) {
        if (s1[i] != s2[i]) return s1[i] - s2[i];
        if (s1[i] == '\0') break;
    }
    return 0;
}

// --- DISPLAY DRIVER FUNCTIONS ---
void clear_screen() {
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        vga_buffer[i] = (COLOR_DEFAULT << 8) | ' ';
    }
}

void print_string(const char* str, int row, int col, uint8_t color) {
    int index = (row * SCREEN_WIDTH) + col;
    for (int i = 0; str[i] != '\0'; i++) {
        vga_buffer[index++] = (color << 8) | str[i];
    }
}

// --- KEYBOARD DRIVER (Polling Mode) ---
uint8_t get_scancode() {
    // Wait until the keyboard buffer has data available
    while ((inb(0x64) & 1) == 0);
    return inb(0x60);
}

// --- INTERACTIVE MENU HANDLING ---
void draw_menu() {
    clear_screen();
    
    print_string("=== Select An OS To Start ===", 2, 5, COLOR_DEFAULT);
    
    // Render Option 1
    uint8_t color1 = (current_selection == 0) ? COLOR_SELECT : COLOR_DEFAULT;
    print_string((current_selection == 0) ? "-> 1. Microkernel OS" : "   1. Microkernel OS", 5, 7, color1);
    
    // Render Option 2
    uint8_t color2 = (current_selection == 1) ? COLOR_SELECT : COLOR_DEFAULT;
    print_string((current_selection == 1) ? "-> 2. Recovery Console" : "   2. Recovery Console", 7, 7, color2);
}

void boot_selected_os() {
    clear_screen();
    
    const char* target = (current_selection == 0) ? "OS_A" : "OS_B";
    print_string("Searching file system...", 10, 5, COLOR_DEFAULT);
    
    // Search our custom File System table structure
    FileEntry* found_file = 0;
    for (int i = 0; i < 2; i++) {
        if (strncmp(fs_table[i].name, target, FILE_NAME_LEN) == 0) {
            found_file = &fs_table[i];
            break;
        }
    }
    
    if (found_file) {
        print_string("Success! Loading kernel blocks...", 12, 5, COLOR_DEFAULT);
        // Note: At this stage, you would call your disk read function:
        // read_sectors(found_file->start_sector, found_file->sector_count, TARGET_MEMORY_ADDRESS);
    } else {
        print_string("Error: OS Image not found in table!", 12, 5, COLOR_DEFAULT);
    }
    
    // Halt the CPU
    while(1) { __asm__ volatile("hlt"); }
}

// --- KERNEL ENTRY POINT ---
void kernel_main() {
    // Hide blinking hardware cursor by writing to VGA CRT controller ports
    inb(0x3DA); // Reset flip-flop
    // Optional hardware cursor disabling code can go here
    
    while (1) {
        draw_menu();
        
        uint8_t scancode = get_scancode();
        
        switch (scancode) {
            case 0x48: // Up Arrow Scancode
                current_selection = 0;
                break;
            case 0x50: // Down Arrow Scancode
                current_selection = 1;
                break;
            case 0x1C: // Enter Key Scancode
                boot_selected_os();
                return;
            default:
                break; // Ignore other keys
        }
    }
}
