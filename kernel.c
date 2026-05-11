#include "kernel.h"
#include "memory.h"
#include "serial.h"
#include "vga.h"
extern void idt_init();
void kernel_main(multiboot_info_t *mb) {
  idt_init();
  serial_init();
  write_char('S');
  write_char('E');
  write_char('R');
  write_char('I');
  write_char('A');
  write_char('L');
  write_char('\n');
  if (!(mb->flags & (1 << 6)))
    return;

  vga_init();
  display("Welcome to MK1 OS\n");
  display("Memory map loaded\n");
  display_RAM(mb);

  while (1)
    ;
}
