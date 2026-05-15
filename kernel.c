#include "kernel.h"
#include "memory.h"
#include "paging.h"
#include "serial.h"
#include "vga.h"
extern void idt_init();
void kernel_main(multiboot_info_t *mb) {
  idt_init();
  serial_init();
  serial_write_str("SERIAL INITIALIZED\n");

  if (!(mb->flags & (1 << 6)))
    return;

  vga_init();
  display("Welcome to MK1 OS\n");
  display("Multiboot info at: 0x");
  display_hex((uint32_t)mb);
  display("\n");

  pmm_init(mb);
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

  display("Enabling Paging...\n");
  paging_init();
  display("Paging enabled successfully!\n");

  while (1)
    ;
}
