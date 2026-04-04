// from qloader for testing TODO: write own VGA Driver

#include <stdint.h>
#include <stddef.h>
#include "vga.h" 
#include "../lib/io.h"     

#define VD_COLS (80 * 2)
#define VD_ROWS 25
#define VIDEO_BOTTOM ((VD_ROWS * VD_COLS) - 2)

static void escape_parse(char c);
static void vgaput(char c);

static char *video_mem = (char *)0xb8000;
static size_t cursor_offset = 0;
static int cursor_status = 1;
static uint8_t text_palette = 0x07;
static uint8_t cursor_palette = 0x70;

static int escape = 0;
static int esc_value0 = 0, esc_value1 = 0;
static int *esc_value = &esc_value0;
static int esc_default0 = 1, esc_default1 = 1;
static int *esc_default = &esc_default0;

static void clear_cursor(void) {
    video_mem[cursor_offset + 1] = text_palette;
}

static void draw_cursor(void) {
    if (cursor_status) video_mem[cursor_offset + 1] = cursor_palette;
}

static void scroll(void) {
    for (size_t i = 0; i <= VIDEO_BOTTOM - VD_COLS; i++)
        video_mem[i] = video_mem[i + VD_COLS];

    for (size_t i = VIDEO_BOTTOM; i > VIDEO_BOTTOM - VD_COLS; i -= 2) {
        video_mem[i + 1] = text_palette;
        video_mem[i] = ' ';
    }
}

void text_clear(void) {
    clear_cursor();
    for (size_t i = 0; i <= VIDEO_BOTTOM; i += 2) {
        video_mem[i] = ' ';
        video_mem[i + 1] = text_palette;
    }
    cursor_offset = 0;
    draw_cursor();
}

void init_vga(void) {
    outb(0x3d4, 0x0a);
    outb(0x3d5, 0x20);
    text_clear();
}

static int get_x(void) { return (cursor_offset % VD_COLS) / 2; }
static int get_y(void) { return cursor_offset / VD_COLS; }

void set_cursor_pos(int x, int y) {
    clear_cursor();
    cursor_offset = (y * VD_COLS) + (x * 2);
    if (cursor_offset > VIDEO_BOTTOM) cursor_offset = VIDEO_BOTTOM - 1;
    draw_cursor();
}

void vgaout(const char *buf, size_t count) {
    for (size_t i = 0; i < count; i++) vgaput(buf[i]);
}

static void vgaput(char c) {
    if (escape) {
        escape_parse(c);
        return;
    }

    switch (c) {
        case 0x1B: escape = 1; break; 
        case '\n': 
            clear_cursor();
            if (get_y() >= (VD_ROWS - 1)) scroll();
            else set_cursor_pos(0, get_y() + 1);
            draw_cursor();
            break;
        case '\b': 
            if (cursor_offset > 0) {
                clear_cursor();
                cursor_offset -= 2;
                video_mem[cursor_offset] = ' ';
                draw_cursor();
            }
            break;
        default:
            clear_cursor();
            video_mem[cursor_offset] = c;
            video_mem[cursor_offset + 1] = text_palette;
            if (cursor_offset >= VIDEO_BOTTOM) {
                scroll();
                cursor_offset = VIDEO_BOTTOM - (VD_COLS - 2);
            } else {
                cursor_offset += 2;
            }
            draw_cursor();
            break;
    }
}

static uint8_t ansi_colours[] = { 0, 4, 2, 6, 1, 5, 3, 7 };

static void sgr(void) {
    if (esc_value0 >= 30 && esc_value0 <= 37) {
        text_palette = (text_palette & 0xf0) | ansi_colours[esc_value0 - 30];
    } else if (esc_value0 >= 40 && esc_value0 <= 47) {
        text_palette = (text_palette & 0x0f) | (ansi_colours[esc_value0 - 40] << 4);
    }
}

static void escape_parse(char c) {
    if (c >= '0' && c <= '9') {
        *esc_value = (*esc_value * 10) + (c - '0');
        *esc_default = 0;
        return;
    }

    switch (c) {
        case '[': return;
        case ';': 
            esc_value = &esc_value1; 
            esc_default = &esc_default1; 
            return;
        case 'A': 
            set_cursor_pos(get_x(), get_y() - (esc_default0 ? 1 : esc_value0)); break;
        case 'B': 
            set_cursor_pos(get_x(), get_y() + (esc_default0 ? 1 : esc_value0)); break;
        case 'C': 
            set_cursor_pos(get_x() + (esc_default0 ? 1 : esc_value0), get_y()); break;
        case 'D': 
            set_cursor_pos(get_x() - (esc_default0 ? 1 : esc_value0), get_y()); break;
        case 'm': sgr(); break;
        case 'J': if (esc_value0 == 2) text_clear(); break;
        case 'H': 
            set_cursor_pos(esc_default1 ? 0 : esc_value1 - 1, esc_default0 ? 0 : esc_value0 - 1);
            break;
    }

    escape = 0;
    esc_value0 = esc_value1 = 0;
    esc_value = &esc_value0;
    esc_default0 = esc_default1 = 1;
    esc_default = &esc_default0;
}