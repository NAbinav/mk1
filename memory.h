#ifndef MEMORY_H
#define MEMORY_H

#include "kernel.h"

void pmm_init(multiboot_info_t *mb);
uint32_t pmm_alloc_page();
void pmm_free_page(uint32_t addr);
void pmm_mark_used(uint32_t addr);
void pmm_mark_free(uint32_t addr);
void display_RAM(multiboot_info_t *mb);

#endif
