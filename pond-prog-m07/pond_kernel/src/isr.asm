BITS 32
GLOBAL isr_irq1_stub
EXTERN irq_handler

SECTION .text
isr_irq1_stub:
    pusha
    push ds
    push es
    push fs
    push gs

    mov ax, 0x10
    mov ds, ax
    mov es, ax

    push dword 1          
    call irq_handler
    add esp, 4

    pop gs
    pop fs
    pop es
    pop ds
    popa
    iretd
