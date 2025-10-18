#include "vga.h"

static volatile uint16_t* const VGA = (uint16_t*)0xB8000;
static inline uint16_t vga_cell(char c, uint8_t attr) {
    return ((uint16_t)attr << 8) | (uint8_t)c;
}

void vga_clear(uint8_t attr) {
    for (int i = 0; i < 80*25; i++) VGA[i] = vga_cell(' ', attr);
}
void vga_put_at(int row, int col, char c, uint8_t attr) {
    if (row < 0 || row >= 25 || col < 0 || col >= 80) return;
    VGA[row*80 + col] = vga_cell(c, attr);
}
void vga_print_at(int row, int col, const char* s, uint8_t attr) {
    while (*s && col < 80) VGA[row*80 + (col++)] = vga_cell(*s++, attr);
}
