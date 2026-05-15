#include "kernel.h"
#include "vga.h"
#include <stdint.h>

uint32_t bitmap[32768];
extern uint32_t _kernel_end;

void pmm_mark_used(uint32_t addr) {
  uint32_t page_index = addr / 4096;
  bitmap[page_index / 32] |= (1 << (page_index % 32));
}

void pmm_mark_free(uint32_t addr) {
  uint32_t page_index = addr / 4096;
  bitmap[page_index / 32] &= ~(1 << (page_index % 32));
}

void pmm_init(multiboot_info_t *mb) {
  // 1.Mark everything as reserved
  for (int i = 0; i < 32768; i++) {
    bitmap[i] = 0xFFFFFFFF;
  }

  // 2.Mark usable regions as free
  mmap_entry_t *entry = (mmap_entry_t *)mb->mmap_addr;
  while ((uint32_t)entry < mb->mmap_addr + mb->mmap_length) {
    if (entry->type == 1) {
      for (uint64_t addr = entry->base_addr;
           addr < entry->base_addr + entry->length; addr += 4096) {
        pmm_mark_free((uint32_t)addr);
      }
    }
    entry = (mmap_entry_t *)((uint32_t)entry + entry->entry_size + 4);
  }

  // 3.Reserve kernel memory
  for (uint32_t addr = 0x100000; addr < (uint32_t)&_kernel_end; addr += 4096) {
    pmm_mark_used(addr);
  }

  // 4. Reserve first 1MB (BIOS, VGA, etc)
  for (uint32_t addr = 0; addr < 0x100000; addr += 4096) {
    pmm_mark_used(addr);
  }
}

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
uint32_t pmm_alloc_page() {
  for (int i = 0; i < 32728; i++) {
    if (bitmap[i] != 0xFFFFFFFF) {
      for (int j = 0; j < 32; j++) {
        if ((bitmap[i] >> j & 1) == 0) {
          bitmap[i] = bitmap[i] | 1 << j;
          return (i * 32 + j) * 4096;
        }
      }
    }
  }
}

void pmm_free_page(uint32_t addr) {
  uint32_t page_index = addr / 4096;
  uint32_t bitmap_index = page_index / 32;
  uint32_t bit_index = page_index % 32;
  bitmap[bitmap_index] &= ~(1 << bit_index);
}
