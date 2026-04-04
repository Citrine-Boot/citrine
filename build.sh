#!/bin/bash
set -e

mkdir -p build/

C_FILES=$(find main -name "*.c")
O_FILES=""
for file in $C_FILES; do
    filename=$(basename "$file" .c)
    gcc -m64 -ffreestanding -fno-pic -fno-stack-protector \
        -fno-asynchronous-unwind-tables -mno-red-zone \
        -c "$file" -o "build/$filename.o"
    O_FILES="$O_FILES build/$filename.o"
done

nasm -f elf64 main/entry.asm -o build/entry_s2.o

nasm -f bin stage1/boot.asm -o build/boot.bin

ld -m elf_x86_64 -T linker.ld build/entry_s2.o $O_FILES -o build/stage2.bin

cat build/boot.bin build/stage2.bin > citrine.img

truncate -s 1M citrine.img

echo "Done."
qemu-system-x86_64 -drive format=raw,file=citrine.img