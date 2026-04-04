// from qloader for testing TODO: write own VGA Driver

#ifndef VGA_H
#define VGA_H

#include <stddef.h>

void init_vga(void);
void vgaout(const char *, size_t);

#endif