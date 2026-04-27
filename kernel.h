#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>
typedef struct {
  uint32_t flags;       // offset 0
  uint8_t unused[40];   // offsets 4–43, skipping everything in between  as not
                        // using rn
  uint32_t mmap_length; // offset 44
  uint32_t mmap_addr;   // offset 48
} __attribute__((packed)) multiboot_info_t;

typedef struct {
  uint32_t entry_size;
  uint64_t base_addr;
  uint64_t length;
  uint32_t type; // 1_> usable RAM
} __attribute__((packed)) mmap_entry_t;
#endif
