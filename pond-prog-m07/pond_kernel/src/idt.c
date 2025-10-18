#include "idt.h"
#include "util.h"

struct idt_entry idt[256];

void idt_set_gate(int n, void* h) {
    uintptr_t p = (uintptr_t)h;
    idt[n].lo   = (uint16_t)(p & 0xFFFF);
    idt[n].sel  = 0x08;    
    idt[n].zero = 0;
    idt[n].type = 0x8E;    
    idt[n].hi   = (uint16_t)((p >> 16) & 0xFFFF);
}

void idt_init() {
    for (int i = 0; i < 256; i++)
        idt[i].lo = idt[i].sel = idt[i].zero = idt[i].type = idt[i].hi = 0;
    lidt(idt, sizeof(idt)-1);
}
