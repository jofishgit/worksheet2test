#include "source/idt.h"

static struct idt_entry idt[IDT_NUM_ENTRIES];
static struct idt_ptr idtp;

extern void idt_load(u32int idt_ptr_addr);
extern void interrupt_handler_33(void);

void idt_set_gate(u8int num, u32int base, u16int sel, u8int flags) {
    idt[num].offset_low     = (u16int)(base & 0xFFFF);
    idt[num].segment_selector = sel;
    idt[num].zero           = 0;
    idt[num].type_and_attr  = flags;
    idt[num].offset_high    = (u16int)((base >> 16) & 0xFFFF);
}

void idt_install(void) {
    idtp.limit = (u16int)(sizeof(struct idt_entry) * IDT_NUM_ENTRIES - 1);
    idtp.base  = (u32int)&idt;

    for (u32int i = 0; i < IDT_NUM_ENTRIES; i++) {
        idt_set_gate((u8int)i, (u32int)interrupt_handler_33, KERNEL_CS, IDT_INTERRUPT_GATE);
    }

    idt_load((u32int)&idtp);
}
