#include "drivers/vga.h"

void main() {
    init_vga();
    vgaout("== Citrine Bootloader ==", 24);
    vgaout("S", 1);

    while(1) {
        __asm__ ("hlt");
    }
}