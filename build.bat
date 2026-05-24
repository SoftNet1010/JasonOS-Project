@echo off
echo ===================================================
echo   Compiling Custom OS Project Layout via GCC
echo ===================================================

:: 1. Create a build output directory folder if missing
if not exist build mkdir build

:: 2. Compile every single source C module inside the directory map
echo [COMPILING] Processing C Source files...
gcc -m32 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector -nostdlib -I. -c copyfiles.c -o build/copyfiles.o
gcc -m32 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector -nostdlib -I. -c cursor.c -o build/cursor.o
gcc -m32 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector -nostdlib -I. -c firewall.c -o build/firewall.o
gcc -m32 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector -nostdlib -I. -c fs.c -o build/fs.o
gcc -m32 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector -nostdlib -I. -c kernel.c -o build/kernel.o
gcc -m32 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector -nostdlib -I. -c mem.c -o build/mem.o
gcc -m32 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector -nostdlib -I. -c oobe.c -o build/oobe.o
gcc -m32 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector -nostdlib -I. -c setup.c -o build/setup.o
gcc -m32 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector -nostdlib -I. -c vga.c -o build/vga.o
gcc -m32 -ffreestanding -O2 -Wall -Wextra -fno-pie -fno-stack-protector -nostdlib -I. -c wifi.c -o build/wifi.o

:: 3. Assemble your boot block entry assembly vector code
echo [ASSEMBLING] Processing entry boot loader modules...
nasm -f elf32 boot.asm -o build/boot.o

:: 4. Link all generated object workspace chunks using your layout linker
echo [LINKING] Stitching system elements into raw kernel.bin...
ld -m elf_i386 -T linker.ld -o build/kernel.bin build/copyfiles.o build/cursor.o build/firewall.o build/fs.o build/kernel.o build/mem.o build/oobe.o build/setup.o build/vga.o build/wifi.o build/boot.o

echo ===================================================
echo   Build finished! Run 'qemu-system-i386 -kernel build/kernel.bin'
echo ===================================================
pause
