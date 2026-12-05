# UFCFWK-15-2 Operating Systems — Worksheet 2 (Parts 1 & 2)

This repository contains my implementation for **Worksheet 2 (Part 1 & Part 2)**, building a bare-metal 32-bit x86 kernel booted via GRUB with 2D VGA framebuffer output, hardware interrupt handling (IDT & PIC), a buffered PS/2 keyboard driver (`getc` / `readline`), and an interactive terminal shell (`myos>`).

---

## Project Structure

```text
worksheet2/
├── Makefile
├── iso/
│   └── boot/
│       └── grub/
│           └── stage2_eltorito
├── source/
│   ├── loader.asm        # Multiboot header, kernel stack setup, and jump to kmain()
│   ├── link.ld           # Linker script placing kernel at 0x00100000
│   ├── types.h           # Fixed-width integer typedefs (u8int, u16int, u32int, etc.)
│   ├── io.h / io.asm     # Port-mapped I/O wrappers (outb, inb)
│   ├── idt.h / idt.c     # Interrupt Descriptor Table setup
│   ├── idt_load.asm      # lidt assembly routine
│   ├── interrupt.h/.c    # Interrupt dispatcher & PIC acknowledgement
│   ├── interrupt.asm     # Common ISR stub and IRQ1 handler entry
│   ├── shell.h / shell.c # Command parser and interactive terminal prompt
│   └── kmain.c           # Kernel entry point
└── drivers/
    ├── fb.h / fb.c       # 2D VGA text-mode framebuffer driver (80x25)
    ├── pic.h / pic.c     # 8259 PIC remapping and EOI signalling
    └── keyboard.h / .c   # PS/2 scan-code translation, circular buffer, getc & readline
```

---

## Building & Running

To build the kernel ELF binary and bootable ISO image:

```bash
make clean && make
```

To run in QEMU using the curses display:

```bash
qemu-system-i386 -display curses -monitor telnet::45455,server,nowait -serial mon:stdio -boot d -cdrom os.iso -m 32
```

---

## Worksheet 2 — Part 1: Booting, C Runtime & 2D Framebuffer

### Task 1 & 2: Multiboot Loader & Calling C from Assembly
- Defined a valid Multiboot header (`0x1BADB002`) in `source/loader.asm`, reserved a kernel stack in `.bss`, and called `kmain()` linked at `0x00100000` via `source/link.ld`.
- Implemented assembly I/O port routines (`outb` and `inb`) in `source/io.asm` so C drivers can communicate directly with hardware ports.

### Task 3: 2D VGA Framebuffer Driver (`drivers/fb.c`)
- Mapped VGA text memory at `0x000B8000` (`80x25` cells, 2 bytes per cell: ASCII character + foreground/background attribute byte).
- Implemented cursor tracking (`cursor_x`, `cursor_y`), hardware cursor synchronization over VGA ports `0x3D4`/`0x3D5`, color control (`fb_set_color`), positioning (`fb_move`), screen clearing (`fb_clear`), character/string output (`fb_put_char`, `fb_write_string`), and integer formatting (`fb_write_int`).

```c
void fb_write_cell(unsigned int i, char c, unsigned char fg, unsigned char bg) {
    fb[2 * i] = c;
    fb[2 * i + 1] = ((bg & 0x0F) << 4) | (fg & 0x0F);
}
```

### Part 1 Screenshot
> *Insert screenshot of the 2D framebuffer test output (positioned text, colors, and integer output) here.*
>
> `![Worksheet 2 Part 1 Output](screenshots/part1_framebuffer.png)`

---

## Worksheet 2 — Part 2: Inputs, Interrupts & Terminal Shell

### Task 1: Interrupts & Keyboard Input Processing
- Initialized a 256-entry Interrupt Descriptor Table (`idt_install`) and remapped the master/slave 8259 PICs (`pic_remap(0x20, 0x28)`) so hardware IRQs do not collide with CPU exceptions.
- Masked unused IRQ lines so only **IRQ1** (`0x21`, keyboard) fires, and acknowledged interrupts via `pic_acknowledge()`.
- In `keyboard_handler()`, drained pending bytes from PS/2 status port `0x64`, read scan codes from data port `0x60`, ignored key-release break codes (`scancode & 0x80`), and translated make codes into ASCII characters including backspace (`\b`) and enter (`\n`).

```c
while (inb(KEYBOARD_STATUS_PORT) & 0x01) {
    u8int scancode = inb(KEYBOARD_DATA_PORT);
    if (scancode & 0x80) {
        continue;
    }
    char ch = scancode_to_ascii(scancode);
    if (ch != 0) {
        buffer_push(ch);
    }
}
```

### Task 2: Circular Input Buffer API (`getc()` & `readline()`)
- Implemented a fixed-size circular buffer (`key_buf[256]`, `buf_head`, `buf_tail`, `buf_count`) in `drivers/keyboard.c` to decouple asynchronous IRQ1 interrupts from foreground input reads.
- Protected shared buffer state with brief `cli`/`sti` critical sections to prevent race conditions between the ISR and `getc()`.
- **`getc()`**: Atomically pops and returns the next buffered character, or returns `-1` if the buffer is empty.
- **`readline(char *buf, int max_len)`**: Polls `getc()` (halting cleanly with `hlt` while waiting), echoes typed characters, handles `\b` editing safely without underflowing, enforces `max_len - 1` bounds to prevent buffer overflow, and null-terminates the string upon `\n`.

```c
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
```

### Task 3: Terminal Implementation (`source/shell.c`)
- Built an interactive `myos> ` prompt loop using `readline()` to capture user commands.
- Split each input line into the command token and trailing argument string, then dispatched matching entries via a `struct command` lookup table while gracefully handling empty lines and unknown commands.
- Implemented five built-in commands:
  - `help` — Lists all available commands and descriptions.
  - `echo <text>` — Prints the provided argument text to the framebuffer.
  - `clear` — Clears the screen and resets the cursor to `(0, 0)`.
  - `version` — Displays the OS version banner.
  - `shutdown` — Disables interrupts (`cli`) and halts the CPU (`hlt`).

```c
static const struct command commands[] = {
    { "help",     "Show available commands",        cmd_help },
    { "echo",     "Display text: echo <message>",   cmd_echo },
    { "clear",    "Clear the framebuffer screen",   cmd_clear },
    { "version",  "Display OS version",             cmd_version },
    { "shutdown", "Halt the system safely",         cmd_shutdown }
};
```

### Part 2 Screenshots
> *Insert screenshots showing the `myos>` shell running `help`, `echo`, `version`, unknown command handling, and `clear` here.*
>
> `![Worksheet 2 Part 2 Shell](screenshots/part2_shell.png)`