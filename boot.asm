ORG 0x7c00          ; BIOS loads us here
BITS 16             ; 16-bit real mode

section .text
global _start

_start:
    ; Clear screen and set standard text mode
    mov ah, 0x00
    mov al, 0x03
    int 0x10

    ; Hide the blinking hardware cursor
    mov ah, 0x01
    mov cx, 0x2000
    int 0x10

menu_loop:
    ; Draw the menu interface
    call clear_screen
    call draw_menu

    ; Wait for user keypress
    mov ah, 0x00
    int 0x16        ; AH = scan code, AL = ASCII character

    ; Check key inputs
    cmp ah, 0x48    ; Up arrow scan code
    je move_up
    cmp ah, 0x50    ; Down arrow scan code
    je move_down
    cmp ah, 0x1C    ; Enter key scan code
    je select_option
    jmp menu_loop   ; Ignore any other keys

move_up:
    dec byte [selected]
    and byte [selected], 1 ; Keeps value flipping between 0 and 1
    jmp menu_loop

move_down:
    inc byte [selected]
    and byte [selected], 1 ; Keeps value flipping between 0 and 1
    jmp menu_loop

select_option:
    call clear_screen
    cmp byte [selected], 0
    je load_os1
    jmp load_os2

load_os1:
    mov si, msg_os1
    call print_string
    jmp hang

load_os2:
    mov si, msg_os2
    call print_string
    jmp hang

hang:
    jmp $           ; Freeze CPU here after selection

; --- Helper Functions ---

clear_screen:
    mov ah, 0x06    ; Scroll window up function
    mov al, 0       ; Clear entire screen
    mov bh, 0x07    ; Normal attribute (White text, Black background)
    mov cx, 0x0000  ; Top-left corner (0,0)
    mov dx, 0x184F  ; Bottom-right corner (24,79)
    int 0x10
    ret

draw_menu:
    ; 1. Print Title
    mov dh, 2       ; Row 2
    mov dl, 5       ; Column 5
    call move_cursor
    mov si, title_str
    call print_string

    ; 2. Print Option 1
    mov dh, 5       ; Row 5
    mov dl, 7       ; Column 7
    call move_cursor
    cmp byte [selected], 0
    jne .print_opt1
    mov si, pointer_str
    call print_string
.print_opt1:
    mov si, os1_str
    call print_string

    ; 3. Print Option 2
    mov dh, 7       ; Row 7
    mov dl, 7       ; Column 7
    call move_cursor
    cmp byte [selected], 1
    jne .print_opt2
    mov si, pointer_str
    call print_string
.print_opt2:
    mov si, os2_str
    call print_string
    ret

move_cursor:
    mov ah, 0x02    ; Set cursor position function
    mov bh, 0       ; Page 0
    int 0x10
    ret

print_string:
    mov ah, 0x0E    ; Teletype output
.loop:
    lodsb
    cmp al, 0
    je .done
    int 0x10
    jmp .loop
.done:
    ret

; --- Data Section ---
selected    db 0    ; Tracks which option is highlighted (0 or 1)

title_str   db '=== Select An OS To Start ===', 0
pointer_str db '-> ', 0
os1_str     db '1. JasonOS', 0
os2_str     db '2. Legacy Recovery Console', 0

msg_os1     db ' Starting up', 0
msg_os2     db 'Please wait...', 0

; Boot sector filler
times 510-($-$$) db 0
dw 0xAA55
