#include "drivers/fb.h"
#include "drivers/pic.h"
#include "drivers/keyboard.h"
#include "source/shell.h"
#include "source/idt.h"
#include "source/io.h"

extern void interrupt_handler_33(void);

int kmain(void) {
    fb_set_color(FB_LIGHT_GREEN, FB_BLACK);
    fb_clear();
    fb_write_string("Worksheet 2 Part 2 - Interrupts & Terminal\n");

    idt_install();
    pic_remap(PIC_1_OFFSET, PIC_2_OFFSET);

    /* Mask all IRQs except IRQ1 (bit 1 clear = 0xFD) on master, all on slave */
    outb(PIC_1_DATA, 0xFD);
    outb(PIC_2_DATA, 0xFF);

    keyboard_init();
    idt_set_gate(KEYBOARD_IRQ_VEC, (u32int)interrupt_handler_33, KERNEL_CS, IDT_INTERRUPT_GATE);

    asm volatile("sti");

    shell_run();

    return 0;
}
