#ifndef CITRINE_IO_H
#define CITRINE_IO_H

#include <stdint.h>

#define outb(p, v) ({ __asm__ volatile ("outb %b0, %w1" : : "a"(v), "Nd"(p)); })
#define outw(p, v) ({ __asm__ volatile ("outw %w0, %w1" : : "a"(v), "Nd"(p)); })
#define outl(p, v) ({ __asm__ volatile ("outl %0, %w1"  : : "a"(v), "Nd"(p)); })

#define inb(p) ({ uint8_t _v; __asm__ volatile ("inb %w1, %b0" : "=a"(_v) : "Nd"(p)); _v; })
#define inw(p) ({ uint16_t _v; __asm__ volatile ("inw %w1, %w0" : "=a"(_v) : "Nd"(p)); _v; })
#define inl(p) ({ uint32_t _v; __asm__ volatile ("inl %w1, %0"  : "=a"(_v) : "Nd"(p)); _v; })

#define citrine_wait() ({ outb(0x80, 0); })
#define citrine_halt() ({ __asm__ volatile ("hlt"); })
#define cli() ({ __asm__ volatile ("cli" : : : "memory"); })
#define sti() ({ __asm__ volatile ("sti" : : : "memory"); })

#endif