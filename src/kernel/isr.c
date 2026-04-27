#include <isr.h>
#include <irq.h>
#include <stdint.h>

void isr_handler(uint64_t interrupt) {
    if (interrupt == 128) {
        uint64_t syscall_no;
        asm volatile ("mov %%rax, %0" : "=r"(syscall_no));
        (void)syscall_no;
        return;
    }
    asm volatile ("hlt");
}

void irq_handler(uint64_t interrupt) {
    uint8_t irq_num = interrupt - 32;

    if (irq_num == 0) irq0();
    else if (irq_num == 1) irq1();
    else if (irq_num == 2) irq2();
    else if (irq_num == 3) irq3();
    else if (irq_num == 4) irq4();
    else if (irq_num == 5) irq5();
    else if (irq_num == 6) irq6();
    else if (irq_num == 7) irq7();
    else if (irq_num == 8) irq8();
    else if (irq_num == 9) irq9();
    else if (irq_num == 10) irq10();
    else if (irq_num == 11) irq11();
    else if (irq_num == 12) irq12();
    else if (irq_num == 13) irq13();
    else if (irq_num == 14) irq14();
    else if (irq_num == 15) irq15();

    if (interrupt >= 32 && interrupt < 48) {
        if (irq_num >= 8)
            asm volatile ("outb %0, %1" : : "a"((uint8_t)0x20), "d"((uint16_t)0xA0));
        asm volatile ("outb %0, %1" : : "a"((uint8_t)0x20), "d"((uint16_t)0x20));
    }
}