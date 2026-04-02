#!/bin/bash

mkdir -p build/

nasm -f bin boot.asm -o build/boot.bin

dd if=/dev/zero of=citrine.img bs=1024 count=1440

dd if=build/boot.bin of=citrine.img conv=notrunc


qemu-system-x86_64 -drive format=raw,file=citrine.img