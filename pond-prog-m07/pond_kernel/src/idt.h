#ifndef IDT_H
#define IDT_H
#include <stdint.h>

struct idt_entry {
    uint16_t lo, sel;
    uint8_t zero, type;
    uint16_t hi;
} __attribute__((packed));

extern struct idt_entry idt[256];

void idt_init();
void idt_set_gate(int n, void* h);

#endif
