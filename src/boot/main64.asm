global long_mode_start
extern kernel_main
extern mbinfo

section .text
bits 64
long_mode_start:
    mov ax, 0
    mov ss, ax
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    mov rdi, 0x36d76289    ; Magic number MULTIBOOT2_BOOTLOADER_MAGIC
    mov rsi, [mbinfo]      ; Boot info pointer from global variable
    
    call kernel_main
    
    hlt