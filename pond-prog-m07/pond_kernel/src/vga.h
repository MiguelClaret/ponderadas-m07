#ifndef VGA_H
#define VGA_H
#include <stdint.h>

void vga_clear(uint8_t attr);
void vga_put_at(int row, int col, char c, uint8_t attr);
void vga_print_at(int row, int col, const char* s, uint8_t attr);

#endif
