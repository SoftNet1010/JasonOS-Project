#ifndef OOBE_H
#define OOBE_H

// Configuration data storage structure
typedef struct {
    char username[32];
    int setup_complete;
} oobe_config_t;

// State management for the setup wizard pages
typedef enum {
    STATE_WELCOME,
    STATE_USERNAME,
    STATE_COMPLETE
} oobe_state_t;

// Core OOBE engine control functions
void oobe_init(void);
void oobe_run(void);

// External video display helpers required from your main.c file
extern void clear_screen(void);
extern void print_string(const char* str);
extern void print_char(char c);
extern void set_cursor(int x, int y);

#endif
