# --- Compiler Configurations ---
# Use standard x86 cross-compilers. If building natively on a 64-bit Linux box,
# use gcc/ld with standard architecture override flags forced.
CC = gcc
LD = ld
ASM = nasm

# Compiling flags for pure raw computer hardware development:
# -m32: Force 32-bit x86 compilation environment
# -ffreestanding: Do not expect standard C library implementations
# -fno-pie / -fno-stack-protector: Disable modern OS protection overlays
CFLAGS = -m32 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector -nostdlib -I.
ASFLAGS = -f elf32
LDFLAGS = -m elf_i386 -T linker.ld

# --- Automated File Discovery Paths ---
# Dynamically gathers all .c files in your working directory
C_SOURCES = $(wildcard *.c)
HEADERS   = $(wildcard *.h)

# Translates source maps into local object workspace targets
# Example: kernel.c -> build/kernel.o
OBJ = $(patsubst %.c, build/%.o, $(C_SOURCES)) build/boot.o

# Final linked destination payload outputs
KERNEL_BIN = build/kernel.bin

# --- Main Compiling Operations ---
.PHONY: all clean run

# Default target action executed when just typing 'make'
all: build_dir $(KERNEL_BIN)

# Link all generated individual component blocks together into the core binary
$(KERNEL_BIN): $(OBJ)
	@echo "[LINKING] Generating final OS runtime image: $@"
	$(LD) $(LDFLAGS) -o $@ $^

# Rule for building your assembly entry code/boot sectors
build/%.o: %.asm
	@echo "[ASSEMBLING] $<"
	$(ASM) $(ASFLAGS) $< -o $@

# General compilation blueprint rules mapping .c source logic into object outputs
build/%.o: %.c $(HEADERS)
	@echo "[COMPILING] $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Helper to automatically spin up a dedicated directory layer for object organization
build_dir:
	@mkdir -p build

# Wipe out past intermediate code files to force a clean full system recompilation pass
clean:
	@echo "[CLEANING] Removing previous compilation objects..."
	@rm -rf build

# Fire up QEMU straight from your terminal to instantly test your custom OS build layout
run: all
	@echo "[EMULATOR] Launching QEMU sandbox testing environment..."
	qemu-system-i386 -kernel $(KERNEL_BIN)
