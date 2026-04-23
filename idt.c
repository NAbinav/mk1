#include "keyboard.h"
#include "pic.h"
#include "port.h"
#include "vga.h"
#include <stdint.h>
typedef struct {
  uint16_t offset_1;
  uint16_t selector;
  uint8_t zero;
  uint8_t attribute; // has Gate type -> 4 bits , DPL(to specify the CPU
                     // privilege level) 2 but and P 1 bit for saying present
  uint16_t offset_2;
} __attribute__((packed)) IDTR;

IDTR idt[256];

void divide_error() {}

void set_entry(int n, void (*handler)()) {
  uint32_t addr = (uint32_t)handler;
  idt[n].offset_1 = addr & 0xFFFF;
  idt[n].offset_2 = addr >> 16;
  idt[n].selector = 0x08;
  idt[n].zero = 0;
  idt[n].attribute = 0x8E;
}

void timer_handler() {
  volatile char *vga = (volatile char *)0xB8000;
  // vga[4] = 'T';
  // vga[5] = 0x07;
  outb(0x20, 0x20);
}

void newline() {
  row++;
  col = 0;
}

void keyboard_handler() {
  volatile char *vga = (volatile char *)0xB8000;
  uint8_t val = inb(0x60);
  outb(0x20, 0x20);
  scancode_to_ascii[0x1C] = '\n';
  char ch = scancode_to_ascii[val];
  if (ch == 0) {
    return;
  }
  if (ch == '\n') {
    newline();
    return;
  }

  vga[(row * 80 + col) * 2] = ch;
  vga[(row * 80 + col) * 2 + 1] = 0x07; // red color so it's obvious
  col++;
  if (col >= 80)
    newline();
}
void idt_init() {
  // set_entry(0, divide_error);
  pic_init();
  extern void timer_stub();
  extern void keyboard_stub();
  set_entry(32, timer_stub); // IRQ0 = timer = IDT 32
  set_entry(33, keyboard_stub);
  asm volatile("lidt (idt_descriptor)");
  asm volatile("sti"); // enable interrupts
}
