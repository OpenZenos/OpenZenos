section .bss
global_stack_placement:
    resb 8

align 16
my_stack_bottom:
    resb 4096
my_stack_top:

; Global pointer to the most recently saved interrupt frame
global current_frame
current_frame:
    resq 1

section .text
extern isr_handler
extern irq_handler

%macro ISR_NOERRCODE 1
global isr_%1
isr_%1:
    push 0
    push %1
    jmp common_stub
%endmacro

%macro ISR_ERRCODE 1
global isr_%1
isr_%1:
    push %1
    jmp common_stub
%endmacro

%macro IRQ 2
global irq_%1
irq_%1:
    push 0
    push %2
    jmp irq_common_stub
%endmacro

common_stub:
    ; Save all registers on the current stack
    push rax
    push rbx
    push rcx
    push rdx
    push rsi
    push rdi
    push rbp
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15
    
    ; Save the frame pointer (current RSP) to global variable
    mov [current_frame], rsp
    
    ; Get interrupt number (skip 15 regs * 8 = 120 bytes)
    mov rdi, [rsp + 120]
    mov [global_stack_placement], rsp
    call isr_handler
    mov rsp, [global_stack_placement]
    
    ; Restore registers
    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rbp
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    pop rax
    
    add rsp, 16          ; Remove interrupt number and error code
    sti
    iretq

irq_common_stub:
    ; Save all registers on the current stack
    push rax
    push rbx
    push rcx
    push rdx
    push rsi
    push rdi
    push rbp
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15
    
    ; Save the frame pointer (current RSP) to global variable
    mov [current_frame], rsp
    
    ; Get interrupt number (skip 15 regs * 8 = 120 bytes)
    mov rdi, [rsp + 120]
    call irq_handler
    
    ; Restore registers
    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rbp
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    pop rax
    
    add rsp, 16          ; Remove interrupt number and error code
    sti
    iretq

; ============================================
; ISR/IRQ Definitions
; ============================================
ISR_NOERRCODE 0
ISR_NOERRCODE 1
ISR_NOERRCODE 2
ISR_NOERRCODE 3
ISR_NOERRCODE 4
ISR_NOERRCODE 5
ISR_NOERRCODE 6
ISR_NOERRCODE 7
ISR_ERRCODE   8
ISR_NOERRCODE 9
ISR_ERRCODE   10
ISR_ERRCODE   11
ISR_ERRCODE   12
ISR_ERRCODE   13
ISR_ERRCODE   14
ISR_NOERRCODE 15
ISR_NOERRCODE 16
ISR_ERRCODE   17
ISR_NOERRCODE 18
ISR_NOERRCODE 19
ISR_NOERRCODE 20
ISR_NOERRCODE 21
ISR_NOERRCODE 22
ISR_NOERRCODE 23
ISR_NOERRCODE 24
ISR_NOERRCODE 25
ISR_NOERRCODE 26
ISR_NOERRCODE 27
ISR_NOERRCODE 28
ISR_NOERRCODE 29
ISR_NOERRCODE 30
ISR_NOERRCODE 31

IRQ 0, 32
IRQ 1, 33
IRQ 2, 34
IRQ 3, 35
IRQ 4, 36
IRQ 5, 37
IRQ 6, 38
IRQ 7, 39
IRQ 8, 40
IRQ 9, 41
IRQ 10, 42
IRQ 11, 43
IRQ 12, 44
IRQ 13, 45
IRQ 14, 46
IRQ 15, 47

ISR_NOERRCODE 128
