bits 32
global _start
extern main

section .entry

_start:
    mov edi, 0x1000   
    mov cr3, edi
    xor eax, eax
    mov ecx, 4096
    rep stosd
    mov edi, cr3

    mov dword [edi], 0x2003      
    mov dword [edi + 0x1000], 0x3003
    mov dword [edi + 0x2000], 0x0083

    mov eax, cr4
    or eax, 1 << 5
    mov cr4, eax

    mov ecx, 0xC0000080          
    rdmsr
    or eax, 1 << 8             
    wrmsr

    mov eax, cr0
    or eax, 1 << 31             
    mov cr0, eax

    jmp 0x18:init_64bit

bits 64
init_64bit:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    call main
    hlt