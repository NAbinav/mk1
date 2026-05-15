all:
	i686-elf-as boot.s -o boot.o
	i686-elf-gcc -ffreestanding -m32 -Iinclude -c vga.c -o vga.o
	i686-elf-gcc -ffreestanding -m32 -Iinclude -c keyboard.c -o keyboard.o
	i686-elf-gcc -ffreestanding -m32 -Iinclude -c kernel.c -o kernel.o
	i686-elf-gcc -ffreestanding -m32 -Iinclude -c idt.c -o idt.o
	i686-elf-gcc -ffreestanding -m32 -Iinclude -c pic.c -o pic.o
	i686-elf-gcc -ffreestanding -m32 -Iinclude -c port.c -o port.o
	i686-elf-gcc -ffreestanding -m32 -Iinclude -c memory.c -o memory.o
	i686-elf-gcc -ffreestanding -m32 -Iinclude -c serial.c -o serial.o
	i686-elf-gcc -ffreestanding -m32 -Iinclude -c paging.c -o paging.o
	i686-elf-gcc -T linker.ld -o kernel.bin -ffreestanding -Iinclude -nostdlib boot.o kernel.o idt.o pic.o port.o keyboard.o vga.o memory.o serial.o paging.o -lgcc
	mkdir -p isodir/boot/grub
	cp kernel.bin isodir/boot/
	cp grub.cfg isodir/boot/grub/
	grub-mkrescue -o mk1os.iso isodir
run:
	qemu-system-i386 -cdrom mk1os.iso -serial stdio
clean:
	rm -f *.o *.bin *.iso
	rm -rf isodir
