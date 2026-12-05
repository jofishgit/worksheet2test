#ifndef INCLUDE_KEYBOARD_H
#define INCLUDE_KEYBOARD_H

#include "source/types.h"
#include "source/interrupt.h"

#define KEYBOARD_DATA_PORT   0x60
#define KEYBOARD_STATUS_PORT 0x64
#define KEYBOARD_IRQ_VEC     0x21
#define KEYBOARD_BUF_SIZE    256

void keyboard_init(void);
void keyboard_handler(struct cpu_state cpu, u32int interrupt, struct stack_state stack);
char scancode_to_ascii(u8int scancode);

/* Task 2: Input Buffer API */
int getc(void);
int readline(char *buf, int max_len);

#endif
