#include "util.h"
#include "vga.h"
#include "idt.h"
#include "pic.h"
#include "keyboard.h"
#include "game.h"

extern void isr_irq1_stub(void);

void kernel_main(void) {
    cli();

    idt_init();
    idt_set_gate(0x21, isr_irq1_stub);
    pic_remap();

    vga_clear(0x07);
    game_init();

    sti();

    while (1) {
        char ch;
        if (kb_pop(&ch)) {
            game_step(ch);
        } else {
            __asm__ __volatile__("hlt");
        }
    }
}
