#include "copyfiles.h"

// Define a safe mock system installation payload manifest
static const virtual_file_t installation_source_manifest[] = {
    {"/sys/kernel.sys",   "SYSTEM_CORE_EXEC_DATA_7C00_X86_64", 34},
    {"/sys/drivers.cfg",  "KEYBOARD=1\nVGA_TEXT=1\nPORT_IO=1", 33},
    {"/bin/shell.bin",    "CLI_SHELL_INTERFACE_INIT_LOOP_RUN", 33},
    {"/user/desktop.cfg", "THEME=DEFAULT_BLUE\nWALLPAPER=NONE", 33},
    {"/docs/readme.txt",  "Welcome to your shiny new custom OS build!", 41}
};

// Calculate total item count in manifest safely at compile time
#define TOTAL_FILES (sizeof(installation_source_manifest) / sizeof(virtual_file_t))

// A basic busy-wait delay function to simulate disk rotation latency
static void simulate_disk_latency(volatile int count) {
    while (count > 0) {
        count--;
    }
}

// Visual interface component: draws an ASCII loading progress bar line
static void draw_progress_bar(int current, int total) {
    int percentage = (current * 100) / total;
    int bars_to_fill = (current * 20) / total; // 20 character wide gauge

    set_cursor(25, 14);
    print_string("[");
    
    for (int i = 0; i < 20; i++) {
        if (i < bars_to_fill) {
            print_char('#'); // Filled chunk
        } else {
            print_char('-'); // Empty track
        }
    }
    
    print_string("] ");
    
    // Manual integer-to-string print layout helper for percentage display
    if (percentage == 100) {
        print_string("100%");
    } else {
        print_char('0' + (percentage / 10));
        print_char('0' + (percentage % 10));
        print_char('%');
    }
}

// Mock variable representing the system's hard drive space registry
static int virtual_disk_written_bytes = 0;

void copyfiles_init(void) {
    virtual_disk_written_bytes = 0;
}

int copyfiles_run_installation(void) {
    set_cursor(25, 8);
    print_string("============= INSTALLING SYSTEM FILES =============");

    for (size_t i = 0; i < TOTAL_FILES; i++) {
        // 1. Update text info coordinates for current active record item target
        set_cursor(25, 11);
        print_string("Copying:                                       "); // Clear space
        set_cursor(34, 11);
        print_string(installation_source_manifest[i].filename);

        // 2. Simulate data transfers (sector read/write loop iterations)
        for (size_t chunk = 0; chunk <= installation_source_manifest[i].size; chunk++) {
            // High loop delay values prevent screen text flickering on fast CPUs
            simulate_disk_latency(2000000); 
        }

        // 3. Increment counter tracking byte allocations written successfully
        virtual_disk_written_bytes += installation_source_manifest[i].size;

        // 4. Update the visual gauge display tracking the operation sequence status
        draw_progress_bar(i + 1, TOTAL_FILES);
    }

    set_cursor(25, 17);
    print_string("File layout deployment completed successfully!");
    simulate_disk_latency(90000000); // Give the user a moment to see completion notice
    return 1;
}
