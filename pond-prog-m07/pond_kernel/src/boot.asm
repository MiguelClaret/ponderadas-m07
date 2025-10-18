; src/boot.asm (NASM, 16-bit real mode, 512 bytes)
BITS 16
ORG 0x7C00

; ==== Definições usadas antes do uso ====
%define CODE_SEL 0x08
%define DATA_SEL 0x10

; Você pode sobrescrever via -D KERNEL_SECTORS=NN no make
%ifndef KERNEL_SECTORS
%define KERNEL_SECTORS 200
%endif

%define KERNEL_LOAD_SEG 0x1000      ; ES:BX = 0x1000:0000 => 0x00010000 fis.
%define KERNEL_LOAD_OFF 0x0000

start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00

    ; guarde o drive de boot que a BIOS passou em DL
    mov [BootDrive], dl

    ; Mensagem
    mov si, msg_boot
.print:
    lodsb
    or al, al
    jz .load
    mov ah, 0x0E
    int 0x10
    jmp .print

.load:
    ; marcador de debug: vamos carregar
    mov al, 'L'
    mov ah, 0x0E
    int 0x10

    ; Configura destino de leitura (ES:BX)
    mov ax, KERNEL_LOAD_SEG
    mov es, ax
    xor bx, bx

    ; int 13h, ah=02h (Read Sectors), drive = DL (da BIOS!)
    mov dl, [BootDrive]   ; << ESSENCIAL
    mov ah, 0x02          ; função: ler setores
    mov al, KERNEL_SECTORS
    mov ch, 0x00          ; cilindro 0
    mov cl, 0x02          ; setor 2 (1 é o boot)
    mov dh, 0x00          ; cabeçote 0
    int 0x13
    jc disk_error         ; se falhar, trava (vai mostrar 'E')

    ; marcador de debug: leitura OK
    mov al, '.'
    mov ah, 0x0E
    int 0x10

; Habilitar A20 (atalho simples)
enable_a20:
    in al, 0x64
.wait1: test al, 2
    jnz .wait1
    mov al, 0xD1
    out 0x64, al
.wait2: in al, 0x64
    test al, 2
    jnz .wait2
    mov al, 0xDF
    out 0x60, al

; GDT e modo protegido
    lgdt [gdt_descriptor]

    mov eax, cr0
    or eax, 1
    mov cr0, eax
    jmp CODE_SEL:protected_entry

[BITS 32]
protected_entry:
    mov ax, DATA_SEL
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov esp, 0x9FC00

    ; copiar kernel de 0x00010000 -> 0x00100000
    mov esi, 0x00010000
    mov edi, 0x00100000
    mov ecx, (KERNEL_SECTORS*512)/4
    rep movsd

    ; saltar para a entrada do kernel (linkada em 0x00100000)
    jmp 0x00100000

disk_error:
    mov al, 'E'
    mov ah, 0x0E
    int 0x10
    hlt
    jmp $

; ---------------- GDT mínima ----------------
ALIGN 8
gdt:
    dq 0x0000000000000000         ; null
    dq 0x00CF9A000000FFFF         ; code: base=0, limit=0xFFFFF, gran=4K, 32-bit
    dq 0x00CF92000000FFFF         ; data

gdt_descriptor:
    dw gdt_end - gdt - 1
    dd gdt
gdt_end:

BootDrive db 0

msg_boot db "Booting kernel...",0

TIMES 510-($-$$) db 0
DW 0xAA55
