#include "source/interrupt.h"
#include "drivers/pic.h"

static isr_t interrupt_handlers[256];

void register_interrupt_handler(u8int interrupt, isr_t handler) {
    interrupt_handlers[interrupt] = handler;
}

void interrupt_handler(struct cpu_state cpu, u32int interrupt, struct stack_state stack) {
    if (interrupt_handlers[interrupt] != 0) {
        interrupt_handlers[interrupt](cpu, interrupt, stack);
    }

    if (interrupt >= PIC_1_OFFSET && interrupt <= PIC_2_END) {
        pic_acknowledge(interrupt);
    }
}
