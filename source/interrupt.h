#ifndef INCLUDE_INTERRUPT_H
#define INCLUDE_INTERRUPT_H

#include "source/types.h"

struct cpu_state {
    u32int eax;
    u32int ebx;
    u32int ecx;
    u32int edx;
    u32int esi;
    u32int edi;
    u32int ebp;
} __attribute__((packed));

struct stack_state {
    u32int error_code;
    u32int eip;
    u32int cs;
    u32int eflags;
} __attribute__((packed));

typedef void (*isr_t)(struct cpu_state cpu, u32int interrupt, struct stack_state stack);

void register_interrupt_handler(u8int interrupt, isr_t handler);
void interrupt_handler(struct cpu_state cpu, u32int interrupt, struct stack_state stack);

#endif
