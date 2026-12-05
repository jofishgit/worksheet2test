#include "drivers/keyboard.h"
#include "source/io.h"
#include "drivers/fb.h"

static const char scancode_map[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0, ' '
};

/* Circular buffer for Task 2 */
static volatile char key_buf[KEYBOARD_BUF_SIZE];
static volatile unsigned int buf_head = 0;
static volatile unsigned int buf_tail = 0;
static volatile unsigned int buf_count = 0;

static void buffer_push(char c) {
    if (buf_count >= KEYBOARD_BUF_SIZE) {
        return; /* Drop oldest/new on overflow to keep bounds safe */
    }
    key_buf[buf_head] = c;
    buf_head = (buf_head + 1) % KEYBOARD_BUF_SIZE;
    buf_count++;
}

char scancode_to_ascii(u8int scancode) {
    if (scancode < 128) {
        return scancode_map[scancode];
    }
    return 0;
}

int getc(void) {
    asm volatile("cli");
    if (buf_count == 0) {
        asm volatile("sti");
        return -1;
    }
    char c = key_buf[buf_tail];
    buf_tail = (buf_tail + 1) % KEYBOARD_BUF_SIZE;
    buf_count--;
    asm volatile("sti");
    return (unsigned char)c;
}

int readline(char *buf, int max_len) {
    if (buf == 0 || max_len <= 1) {
        if (buf != 0 && max_len == 1) {
            buf[0] = '\0';
        }
        return 0;
    }

    int idx = 0;
    for (;;) {
        int ch = getc();
        if (ch < 0) {
            asm volatile("hlt");
            continue;
        }

        char c = (char)ch;
        if (c == '\n') {
            fb_put_char('\n');
            break;
        } else if (c == '\b') {
            if (idx > 0) {
                idx--;
                fb_put_char('\b');
            }
        } else {
            if (idx < max_len - 1) {
                buf[idx++] = c;
                fb_put_char(c);
            }
        }
    }

    buf[idx] = '\0';
    return idx;
}

void keyboard_handler(struct cpu_state cpu, u32int interrupt, struct stack_state stack) {
    (void)cpu;
    (void)interrupt;
    (void)stack;

    while (inb(KEYBOARD_STATUS_PORT) & 0x01) {
        u8int scancode = inb(KEYBOARD_DATA_PORT);

        /* Ignore key releases (bit 7 set) */
        if (scancode & 0x80) {
            continue;
        }

        char ch = scancode_to_ascii(scancode);
        if (ch != 0) {
            buffer_push(ch);
        }
    }
}

void keyboard_init(void) {
    buf_head = 0;
    buf_tail = 0;
    buf_count = 0;
    register_interrupt_handler(KEYBOARD_IRQ_VEC, keyboard_handler);
}
