all:
	i686-elf-as boot.s -o boot.o
	i686-elf-gcc -ffreestanding -m32 -c kernel.c -o kernel.o
	i686-elf-gcc -ffreestanding -m32 -c idt.c -o idt.o
	i686-elf-gcc -ffreestanding -m32 -c pic.c -o pic.o
	i686-elf-gcc -ffreestanding -m32 -c port.c -o port.o
	i686-elf-gcc -T linker.ld -o kernel.bin -ffreestanding -nostdlib boot.o kernel.o idt.o pic.o port.o -lgcc
	mkdir -p isodir/boot/grub
	cp kernel.bin isodir/boot/
	cp grub.cfg isodir/boot/grub/
	grub-mkrescue -o os.iso isodir
run:
	qemu-system-i386 -cdrom os.iso
clean:
	rm -f *.o *.bin *.iso
	rm -rf isodir
