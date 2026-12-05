OBJECTS = source/loader.o source/io.o drivers/fb.o drivers/pic.o source/idt.o source/idt_load.o source/interrupt_asm.o source/interrupt_c.o drivers/keyboard.o source/shell.o source/kmain.o
CC = gcc
AS = nasm
CFLAGS = -I. -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra -c
ASFLAGS = -f elf
LDFLAGS = -T source/link.ld -melf_i386

all: kernel.elf os.iso

kernel.elf: $(OBJECTS) source/link.ld
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf
	cp kernel.elf iso/boot/

source/interrupt_asm.o: source/interrupt.asm
	$(AS) $(ASFLAGS) $< -o $@

source/%.o: source/%.asm
	$(AS) $(ASFLAGS) $< -o $@

drivers/%.o: drivers/%.c drivers/%.h
	$(CC) $(CFLAGS) $< -o $@

source/interrupt_c.o: source/interrupt.c source/interrupt.h drivers/pic.h
	$(CC) $(CFLAGS) $< -o $@

source/%.o: source/%.c
	$(CC) $(CFLAGS) $< -o $@

os.iso: kernel.elf
	genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso

run: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

run-curses: os.iso
	qemu-system-i386 -display curses -monitor telnet::45454,server,nowait -serial mon:stdio -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

clean:
	rm -f source/*.o drivers/*.o kernel.elf os.iso logQ.txt
