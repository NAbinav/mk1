#include "paging.h"
#include <stdint.h>
uint32_t page_directory[1024] __attribute__((aligned(4096)));
uint32_t first_page_table[1024] __attribute__((aligned(4096)));
void load_page_directory(uint32_t *dir) {
  asm volatile("mov %0,%%cr3" ::"r"(dir));
  uint32_t cr0;
  asm volatile("mov %%cr0,%0" : "=r"(cr0));
  cr0 |= 0x80000000;
  asm volatile("mov %0, %%cr0" : : "r"(cr0));
}

void paging_init() {
  for (int i = 0; i < 1024; i++) {
    page_directory[i] = 0x00000002;
  }
  for (int i = 0; i < 1024; i++) {
    first_page_table[i] = (i * 0x1000) | PAGE_PRESENT | PAGE_RW;
  }
  page_directory[0] = ((uint32_t)first_page_table) | PAGE_PRESENT | PAGE_RW;
  load_page_directory(page_directory);
}
