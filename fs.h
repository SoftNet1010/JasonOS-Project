#ifndef FS_H
#define FS_H

#include <stdint.h>

#define FILE_NAME_LEN    4
#define PADDING_LEN      10
#define SECTOR_SIZE      512
#define FILE_ENTRY_SIZE  16

// 16-byte File Entry Structure matching the disk layout
typedef struct {
    char name[FILE_NAME_LEN];
    uint8_t start_sector;
    uint8_t sector_count;
    uint8_t padding[PADDING_LEN];
} __attribute__((packed)) FileEntry;

// Function prototypes
void init_ramdisk(void);
FileEntry* find_file(const char* name);
int read_file_data(FileEntry* file, uint8_t* output_buffer);

#endif // FS_H
