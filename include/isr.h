#ifndef _ISR_H
#define _ISR_H

#include <stdint.h>

void isr_handler(uint64_t interrupt);
void irq_handler(uint64_t interrupt);

#endif