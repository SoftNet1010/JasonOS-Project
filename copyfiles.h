#ifndef COPYFILES_H
#define COPYFILES_H

#include <stddef.h>

// Simple file blueprint metadata
typedef struct {
    const char* filename;
    const char* content;
    size_t size;
} virtual_file_t;

// Primary file installation engine control functions
void copyfiles_init(void);
int copyfiles_run_installation(void);

// External display updates required from your user interface modules
extern void set_cursor(int x, int y);
extern void print_string(const char* str);
extern void print_char(char c);

#endif
