#include "kernel.h"
#include "memory.h"
#include "paging.h"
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
  paging_init();
  pmm_init(mb);
  vga_init();
  display("Welcome to MK1 OS\n");
  display("Memory map loaded\n");
  display_RAM(mb);

  extern uint32_t _kernel_end;
  display("Kernel ends at: 0x");
  display_hex((uint32_t)&_kernel_end);
  display("\n");

  uint32_t p1 = pmm_alloc_page();
  uint32_t p2 = pmm_alloc_page();

  display("Page 1: 0x");
  display_hex(p1);
  display("\n");
  display("Page 2: 0x");
  display_hex(p2);
  display("\n");

  pmm_free_page(p1);
  uint32_t p3 = pmm_alloc_page();

  display("Page 3 (should be same as P1): 0x");
  display_hex(p3);
  display("\n");

  if (p1 == p3 && p1 != p2) {
    display("PMM TEST PASSED\n");
  } else {
    display("PMM TEST FAILED\n");
  }

  while (1)
    ;
}
