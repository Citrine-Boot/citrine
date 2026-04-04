gdt_start:
    dq 0
gdt_code_32:
    dw 0xffff, 0x0
    db 0x0, 10011010b, 11001111b, 0x0
gdt_data_32: 
    dw 0xffff, 0x0
    db 0x0, 10010010b, 11001111b, 0x0
gdt_code_64: 
    dw 0, 0
    db 0, 10011010b, 00100000b, 0 
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start