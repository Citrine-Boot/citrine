org 0x7c00
bits 16

start:
    jmp .skip_bpb
    nop

    times 3-($-$$) db 0
    db "CITRINE "          
    dw 512                 
    db 1                   
    dw 1                   
    times 29 db 0   

.skip_bpb:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7c00
    sti

    mov [boot_drive], dl   

    call read_stage2
    jc disk_error

    cli
    lgdt [gdt_descriptor]
    mov eax, cr0
    or eax, 1
    mov cr0, eax

    jmp 0x08:init_32bit

disk_error:
    mov ah, 0x0e
    mov al, 'E'
    int 0x10
    jmp $

%include "stage1/disk.asm"
%include "stage1/gdt.asm"

boot_drive db 0

bits 32
init_32bit:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x90000       

    jmp 0x7e00             

times 510-($-$$) db 0
dw 0xaa55