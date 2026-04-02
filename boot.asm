bits 16
org 0x7c00

start:
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7c00    

    mov si, msg
    call print
    
    jmp $             

print:
    lodsb         
    or al, al     
    jz .done
    mov ah, 0x0e      
    int 0x10          
    jmp print
.done:
    ret

msg db "Citrine Bootloader", 0

times 510-($-$$) db 0
dw 0xaa55