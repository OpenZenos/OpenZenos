#include <idt.h>
#include <stddef.h>

extern uint64_t isr_0, isr_1, isr_2, isr_3, isr_4, isr_5, isr_6, isr_7;
extern uint64_t isr_8, isr_9, isr_10, isr_11, isr_12, isr_13, isr_14, isr_15;
extern uint64_t isr_16, isr_17, isr_18, isr_19, isr_20, isr_21, isr_22, isr_23;
extern uint64_t isr_24, isr_25, isr_26, isr_27, isr_28, isr_29, isr_30, isr_31;
extern uint64_t irq_0, irq_1, irq_2, irq_3, irq_4, irq_5, irq_6, irq_7;
extern uint64_t irq_8, irq_9, irq_10, irq_11, irq_12, irq_13, irq_14, irq_15;
extern uint64_t isr_128;

static idt_entry_t idt[256];
static idt_ptr_t idt_ptr;

void idt_set_gate(uint8_t vector, uint64_t handler, uint8_t flags, uint16_t selector) {
    idt[vector].base_low = handler & 0xFFFF;
    idt[vector].base_mid = (handler >> 16) & 0xFFFF;
    idt[vector].base_high = (handler >> 32) & 0xFFFFFFFF;
    idt[vector].selector = selector;
    idt[vector].ist = 0;
    idt[vector].attributes = flags;
    idt[vector].reserved = 0;
}

void idt_init(void) {
    idt_ptr.base = (uint64_t)&idt;
    idt_ptr.limit = sizeof(idt) - 1;
    for (int i = 0; i < 256; i++)
        idt_set_gate(i, 0, 0, 0);
    idt_set_gate(0, (uint64_t)&isr_0, 0x8E, 0x08);
    idt_set_gate(1, (uint64_t)&isr_1, 0x8E, 0x08);
    idt_set_gate(2, (uint64_t)&isr_2, 0x8E, 0x08);
    idt_set_gate(3, (uint64_t)&isr_3, 0x8E, 0x08);
    idt_set_gate(4, (uint64_t)&isr_4, 0x8E, 0x08);
    idt_set_gate(5, (uint64_t)&isr_5, 0x8E, 0x08);
    idt_set_gate(6, (uint64_t)&isr_6, 0x8E, 0x08);
    idt_set_gate(7, (uint64_t)&isr_7, 0x8E, 0x08);
    idt_set_gate(8, (uint64_t)&isr_8, 0x8E, 0x08);
    idt_set_gate(9, (uint64_t)&isr_9, 0x8E, 0x08);
    idt_set_gate(10, (uint64_t)&isr_10, 0x8E, 0x08);
    idt_set_gate(11, (uint64_t)&isr_11, 0x8E, 0x08);
    idt_set_gate(12, (uint64_t)&isr_12, 0x8E, 0x08);
    idt_set_gate(13, (uint64_t)&isr_13, 0x8E, 0x08);
    idt_set_gate(14, (uint64_t)&isr_14, 0x8E, 0x08);
    idt_set_gate(15, (uint64_t)&isr_15, 0x8E, 0x08);
    idt_set_gate(16, (uint64_t)&isr_16, 0x8E, 0x08);
    idt_set_gate(17, (uint64_t)&isr_17, 0x8E, 0x08);
    idt_set_gate(18, (uint64_t)&isr_18, 0x8E, 0x08);
    idt_set_gate(19, (uint64_t)&isr_19, 0x8E, 0x08);
    idt_set_gate(20, (uint64_t)&isr_20, 0x8E, 0x08);
    idt_set_gate(21, (uint64_t)&isr_21, 0x8E, 0x08);
    idt_set_gate(22, (uint64_t)&isr_22, 0x8E, 0x08);
    idt_set_gate(23, (uint64_t)&isr_23, 0x8E, 0x08);
    idt_set_gate(24, (uint64_t)&isr_24, 0x8E, 0x08);
    idt_set_gate(25, (uint64_t)&isr_25, 0x8E, 0x08);
    idt_set_gate(26, (uint64_t)&isr_26, 0x8E, 0x08);
    idt_set_gate(27, (uint64_t)&isr_27, 0x8E, 0x08);
    idt_set_gate(28, (uint64_t)&isr_28, 0x8E, 0x08);
    idt_set_gate(29, (uint64_t)&isr_29, 0x8E, 0x08);
    idt_set_gate(30, (uint64_t)&isr_30, 0x8E, 0x08);
    idt_set_gate(31, (uint64_t)&isr_31, 0x8E, 0x08);
    idt_set_gate(32, (uint64_t)&irq_0, 0x8E, 0x08);
    idt_set_gate(33, (uint64_t)&irq_1, 0x8E, 0x08);
    idt_set_gate(34, (uint64_t)&irq_2, 0x8E, 0x08);
    idt_set_gate(35, (uint64_t)&irq_3, 0x8E, 0x08);
    idt_set_gate(36, (uint64_t)&irq_4, 0x8E, 0x08);
    idt_set_gate(37, (uint64_t)&irq_5, 0x8E, 0x08);
    idt_set_gate(38, (uint64_t)&irq_6, 0x8E, 0x08);
    idt_set_gate(39, (uint64_t)&irq_7, 0x8E, 0x08);
    idt_set_gate(40, (uint64_t)&irq_8, 0x8E, 0x08);
    idt_set_gate(41, (uint64_t)&irq_9, 0x8E, 0x08);
    idt_set_gate(42, (uint64_t)&irq_10, 0x8E, 0x08);
    idt_set_gate(43, (uint64_t)&irq_11, 0x8E, 0x08);
    idt_set_gate(44, (uint64_t)&irq_12, 0x8E, 0x08);
    idt_set_gate(45, (uint64_t)&irq_13, 0x8E, 0x08);
    idt_set_gate(46, (uint64_t)&irq_14, 0x8E, 0x08);
    idt_set_gate(47, (uint64_t)&irq_15, 0x8E, 0x08);
    asm volatile ("lidt %0" : : "m"(idt_ptr));
}