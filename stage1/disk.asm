align 4
dap:
    db 0x10            
    db 0             
dap_count:
    dw 32           
dap_offset:
    dw 0x7e00       
dap_segment:
    dw 0x0000      
dap_lba:
    dq 1                  

read_stage2:
    mov ah, 0x42
    mov si, dap
    int 0x13
    ret