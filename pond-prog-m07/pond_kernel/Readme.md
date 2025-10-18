# Kernel com jogo Termo

Este projeto implementa um kernel escrito em Assembly e C que roda diretamente no QEMU. O sistema inicializa a CPU em modo protegido, configura a tabela de interrupções e executa o jogo Termo.

## Vídeo de explicação

[![Assista no YouTube](https://img.youtube.com/vi/u0LhS-w3m9s/0.jpg)](https://www.youtube.com/watch?v=u0LhS-w3m9s)


## O que foi feito

- O bootloader em Assembly é executado pela BIOS, ativa o modo protegido e carrega o kernel na memória.  
- O kernel é iniciado pelo código em Assembly que prepara a pilha e chama a função principal em C.  
- A tabela de interrupções (IDT) é configurada em C e o controlador de interrupções programável (PIC) é remapeado para evitar conflitos.  
- Um stub em Assembly conecta a interrupção de teclado ao handler em C.  
- O driver de teclado traduz scancodes em caracteres e mantém um buffer circular que pode ser lido pelo kernel.  
- O driver de vídeo escreve no modo texto da VGA através do endereço de memória 0xB8000.  
- O jogo Termo foi implementado em C, usando os drivers de teclado e vídeo. O usuário pode digitar palavras de cinco letras, confirmar com Enter, apagar com Backspace e reiniciar com a tecla r. As tentativas são exibidas em uma grade 6x5 com cores diferentes indicando letras corretas, presentes em outra posição ou ausentes.

## Estrutura do projeto

| Arquivo   | Função  |
|----------------|------------------------|
| src/boot.asm | Bootloader executado pela BIOS |
| src/kernel_entry.asm   | Entrada do kernel em Assembly |
| src/isr.asm  | Stub de interrupção  |
| src/linker.ld  | Script do linker  |
| src/kernel.c  | Ponto central do kernel  |
| src/util.h   | Funções utilitárias em Assembly inline  |
| src/vga.c & vga.h | Driver de vídeo em modo texto (VGA)|
| src/idt.c & idt.h | Configuração da tabela de interrupções |
| src/pic.c & pic.h | Controle do PIC (Programmable Interrupt Controller) |
| src/keyboard.c & keyboard.h | Driver de teclado |
| src/game.c & game.h | Implementação do jogo Termo |
| Makefile | automatiza a compilação e execução do projeto|


## Como rodar

Pré-requisitos no Ubuntu ou Debian

```bash
sudo apt-get update
sudo apt-get install -y build-essential nasm qemu-system-x86
```

Compilção e execução:

```bash
make clean
make run
```

## Controles do jogo
- Letras a–z para digitar
- Backspace apaga o último caractere
- Enter confirma a tentativa quando houver cinco letras
- `r` reinicia o jogo após vitória ou derrota

