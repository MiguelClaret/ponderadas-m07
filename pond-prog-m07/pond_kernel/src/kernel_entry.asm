BITS 32
GLOBAL kernel_entry
EXTERN kernel_main

SECTION .text
ALIGN 16
kernel_entry:
    mov esp, 0x200000      

    call kernel_main
.hang:
    hlt
    jmp .hang
