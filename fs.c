#include <stdio.h>
#include <string.h>
#include "fs.h"

// Simulated Storage Drive (3 sectors of 512 bytes each)
uint8_t ramdisk[SECTOR_SIZE * 3];

// Simulates writing a raw file system image onto a storage drive
void init_ramdisk(void) {
    memset(ramdisk, 0, sizeof(ramdisk));

    // --- SECTOR 0: File System Table (Root Directory) ---
    FileEntry* table = (FileEntry*)ramdisk;
    
    // File 1 Entry: "KRNL"
    strncpy(table[0].name, "KRNL", FILE_NAME_LEN);
    table[0].start_sector = 1;
    table[0].sector_count = 1;

    // File 2 Entry: "TEXT"
    strncpy(table[1].name, "TEXT", FILE_NAME_LEN);
    table[1].start_sector = 2;
    table[1].sector_count = 1;

    // --- SECTOR 1: KRNL File Payload ---
    uint8_t* sector1 = &ramdisk[SECTOR_SIZE * 1];
    const char* kernel_mock_data = "[Executable Kernel Code Binary Goes Here]";
    memcpy(sector1, kernel_mock_data, strlen(kernel_mock_data));

    // --- SECTOR 2: TEXT File Payload ---
    uint8_t* sector2 = &ramdisk[SECTOR_SIZE * 2];
    const char* text_mock_data = "Hello World from the C-based flat file system!";
    memcpy(sector2, text_mock_data, strlen(text_mock_data));
}

// Searches the file table for a matching 4-character filename
FileEntry* find_file(const char* name) {
    FileEntry* table = (FileEntry*)ramdisk;
    
    // Scan up to 2 entries maximum for this example
    for (int i = 0; i < 2; i++) {
        if (strncmp(table[i].name, name, FILE_NAME_LEN) == 0) {
            return &table[i]; // Found match
        }
    }
    return NULL; // File not found
}

// Reads file data from storage sectors into a memory buffer
int read_file_data(FileEntry* file, uint8_t* output_buffer) {
    if (!file) return -1;

    // Calculate memory offset on the disk where the file starts
    uint32_t disk_offset = file->start_sector * SECTOR_SIZE;
    uint32_t bytes_to_read = file->sector_count * SECTOR_SIZE;

    // Copy raw data from disk into output target destination
    memcpy(output_buffer, &ramdisk[disk_offset], bytes_to_read);
    return bytes_to_read;
}

int main(void) {
    uint8_t buffer[SECTOR_SIZE] = {0};

    // Format and prepare virtual disk
    init_ramdisk();
    printf("File system initialized.\n\n");

    // Test Case: Look up and read the "TEXT" file
    const char* search_target = "TEXT";
    printf("Searching for file: '%s'...\n", search_target);
    
    FileEntry* file = find_file(search_target);

    if (file != NULL) {
        printf("Success: Found '%s' at Sector %d!\n", search_target, file->start_sector);
        
        read_file_data(file, buffer);
        printf("File contents: %s\n", (char*)buffer);
    } else {
        printf("Error: File not found.\n");
    }

    return 0;
}
