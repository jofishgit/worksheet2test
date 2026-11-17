OBJECTS = source/loader.o source/kmain.o
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector -nostartfiles -nodefaultlibs -Wall -Wextra -c
LDFLAGS = -T source/link.ld -melf_i386

all: kernel.elf os.iso

kernel.elf: $(OBJECTS) source/link.ld
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf
	cp kernel.elf iso/boot/

source/loader.o: source/loader.asm
	nasm -f elf source/loader.asm -o source/loader.o

source/kmain.o: source/kmain.c
	gcc $(CFLAGS) source/kmain.c -o source/kmain.o

os.iso: kernel.elf
	genisoimage -R -b boot/grub/stage2_eltorito -no-emul-boot -boot-load-size 4 -A os -input-charset utf8 -quiet -boot-info-table -o os.iso iso

run: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso -m 32 -d cpu -D logQ.txt

clean:
	rm -f source/*.o kernel.elf os.iso logQ.txt