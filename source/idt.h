#ifndef INCLUDE_IDT_H
#define INCLUDE_IDT_H

#include "source/types.h"

#define IDT_NUM_ENTRIES 256
#define KERNEL_CS       0x08
#define IDT_INTERRUPT_GATE 0x8E

struct idt_entry {
    u16int offset_low;
    u16int segment_selector;
    u8int  zero;
    u8int  type_and_attr;
    u16int offset_high;
} __attribute__((packed));

struct idt_ptr {
    u16int limit;
    u32int base;
} __attribute__((packed));

void idt_set_gate(u8int num, u32int base, u16int sel, u8int flags);
void idt_install(void);

#endif
