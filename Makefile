CFLAGS=-O2 -m32 -mno-red-zone -fno-exceptions -ffreestanding -no-pie -nostdlib -c
LDFLAGS=-m32 -T link.ld -ffreestanding -no-pie -nostdlib

OBJECTS=kernel.o\
		kmain.o\
		console.o\
		port.o\
		init_gdt.o\
		gdt_flush.o\
		init_idt.o\
		idt_table.o\
		idt_flush.o\
		test_interrupt_handler.o

all: kernel.iso

clean:
	rm -f kernel.bin
	rm -f $(OBJECTS) 
	rm -f kernel.iso

kernel.iso: kernel.bin etc/grub/grub.cfg
	mkdir -p isodir/boot/grub
	cp kernel.bin isodir/boot/kernel.bin
	cp etc/grub/grub.cfg isodir/boot/grub/grub.cfg
	grub-mkrescue -o kernel.iso isodir

kernel.bin: $(OBJECTS) 
	$(CC) $(LDFLAGS) -o $@ $^

%.o: %.asm
	nasm -f elf32 -o $@ $<

%.o: %.c
	$(CC) $(CFLAGS) -o $@ $< 

.PHONY: all clean
