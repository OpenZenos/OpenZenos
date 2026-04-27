#include <irq.h>
#include <stdint.h>

volatile uint64_t global_ms=0;


static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "d"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "d"(port));
    return ret;
}

#define PIC1_COMMAND 0x20
#define PIC1_DATA    0x21
#define PIC2_COMMAND 0xA0
#define PIC2_DATA    0xA1
#define ICW1_ICW4    0x01
#define ICW1_INIT    0x10

#define PIT_CHANNEL0_DATA 0x40
#define PIT_COMMAND_REG   0x43

void pit_set_frequency(uint32_t hz) {
    uint32_t divisor = 1193182 / hz;  // 1.193182 MHz input clock
    outb(PIT_COMMAND_REG, 0x36);      // Channel 0, lobyte/hibyte, rate generator
    outb(PIT_CHANNEL0_DATA, divisor & 0xFF);
    outb(PIT_CHANNEL0_DATA, (divisor >> 8) & 0xFF);
}

void irq_remap(void) {
    uint8_t a1 = inb(PIC1_DATA);
    uint8_t a2 = inb(PIC2_DATA);

    outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
    outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
    outb(PIC1_DATA, 0x20);
    outb(PIC2_DATA, 0x28);
    outb(PIC1_DATA, 4);
    outb(PIC2_DATA, 2);
    outb(PIC1_DATA, 0x01);
    outb(PIC2_DATA, 0x01);
    
    outb(PIC1_DATA, 0xFE);
    outb(PIC2_DATA, 0xFF);

    pit_set_frequency(1000);
}

void irq0(void) {
    global_ms++;
}


void irq1(void) {}
void irq2(void) {}
void irq3(void) {}
void irq4(void) {}
void irq5(void) {}
void irq6(void) {}
void irq7(void) {}
void irq8(void) {}
void irq9(void) {}
void irq10(void) {}
void irq11(void) {}
void irq12(void) {}
void irq13(void) {}
void irq14(void) {}
void irq15(void) {}

void irq_init(void) {
    irq_remap();
    asm volatile ("sti");
}

uint64_t timerms(void) {
    return global_ms;
}