#ifndef PAGING_H
#define PAGING_H
#include <stdint.h>

#define PAGE_PRESENT 0x1
#define PAGE_RW 0x2
#define PAGE_USER 0x4

extern uint32_t page_directory[1024];
extern uint32_t first_page_table[1024];

void paging_init();
#endif
