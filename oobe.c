#include "oobe.h"
#include "io.h" // Uses the outb/inb functions we made in the previous turn

static oobe_config_t system_config = { "", 0 };
static oobe_state_t current_state = STATE_WELCOME;

// Read a single raw key stroke from the physical hardware keyboard controller
char keyboard_get_char(void) {
    // Wait for bit 0 of status port 0x64 to turn 1 (Data Ready in Buffer)
    while ((inb(0x64) & 1) == 0);
    
    // Read the scancode byte from the keyboard data port 0x60
    uint8_t scancode = inb(0x60);
    
    // Simple US-QWERTY mapping lookup array for standard text key down presses
    static const char scancode_map[128] = {
        0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
        '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
        0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`', 0,
        '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0, '*', 0, ' '
    };

    // Ignore key release events (where bit 7 of the scancode byte is set)
    if (scancode & 0x80) {
        return 0; 
    }
    
    return scancode_map[scancode];
}

// Reads an entire line of typed text into a memory buffer string safely
void read_input_string(char* buffer, int max_len) {
    int index = 0;
    while (index < max_len - 1) {
        char c = keyboard_get_char();
        if (c == 0) continue; // Skip invalid or release key codes
        
        if (c == '\n') {
            break; // Finished typing entry on Enter key press
        } else if (c == '\b' && index > 0) {
            index--;
            print_char('\b'); // Handle basic backspace display adjustment
        } else if (c != '\b') {
            buffer[index++] = c;
            print_char(c); // Echo character directly back to user
        }
    }
    buffer[index] = '\0'; // Append null terminator safety anchor
}

// Draw screen elements for screen #1: Welcome splash page
void show_welcome_screen(void) {
    clear_screen();
    set_cursor(25, 8);
    print_string("============= SYSTEM OOBE =============");
    set_cursor(25, 10);
    print_string("Welcome to your new operating system setup!");
    set_cursor(25, 12);
    print_string("Press any key to begin configuring...");
    
    while(keyboard_get_char() == 0); // Wait for input step trigger
    current_state = STATE_USERNAME;
}

// Draw screen elements for screen #2: Username request prompt
void show_username_screen(void) {
    clear_screen();
    set_cursor(25, 8);
    print_string("============= CHOOSE USERNAME =============");
    set_cursor(25, 10);
    print_string("Enter a name for your user account:");
    set_cursor(25, 12);
    print_string("Username: ");
    
    read_input_string(system_config.username, 32);
    current_state = STATE_COMPLETE;
}

// Draw screen elements for screen #3: Summary complete validation screen
void show_complete_screen(void) {
    clear_screen();
    set_cursor(25, 8);
    print_string("============= SETUP SUCCESS =============");
    set_cursor(25, 10);
    print_string("Account configured successfully!");
    set_cursor(25, 12);
    print_string("Hello, ");
    print_string(system_config.username);
    set_cursor(25, 15);
    print_string("Booting desktop shell environment... Please wait.");
    
    system_config.setup_complete = 1;
}

// Initialize internal component variables
void oobe_init(void) {
    current_state = STATE_WELCOME;
}

// Primary step machine engine execution loop
void oobe_run(void) {
    while (!system_config.setup_complete) {
        switch (current_state) {
            case STATE_WELCOME:  show_welcome_screen();  break;
            case STATE_USERNAME: show_username_screen(); break;
            case STATE_COMPLETE: show_complete_screen(); break;
        }
    }
}
