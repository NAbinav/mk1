#include "kernel.h"
#include "vga.h"
#include <stdint.h>

uint32_t bitmap[32768];

void memory_init() {}

void set_memory() {}

void clear_memory() {}

void display_RAM(multiboot_info_t *mb) {
  mmap_entry_t *entry = (mmap_entry_t *)mb->mmap_addr;

  while ((uint32_t)entry < mb->mmap_addr + mb->mmap_length) {

    if (entry->type == 1) {
      display("FREE base=0x");
      display_hex((uint32_t)entry->base_addr);
      display(" len=0x");
      display_hex((uint32_t)entry->length);
      display("\n");
    }

    entry = (mmap_entry_t *)((uint32_t)entry + entry->entry_size + 4);
  }
}
