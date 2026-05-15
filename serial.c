#include "port.h"

#define COM1 0x3F8

void serial_init() {
  outb(0x3F9, 0x00); // Disable Interrupt
  outb(0x3FB, 0x80); // DLAB enable
  outb(0x3F8, 0x03); // Low byte
  outb(0x3F9, 0x00); // High Byte
  outb(0x3FB, 0x03); // 8-N-1  Disable DLAB
  outb(0x3FA, 0xC7); // Enable FIFO
  outb(0x3FC, 0x0B); // Enable Modem
}

void write_char(char c) {
  while ((inb(COM1 + 5) & 0x20) == 0)
    ;
  outb(COM1, c);
}

void serial_write_str(const char *str) {
  for (int i = 0; str[i] != '\0'; i++) {
    write_char(str[i]);
  }
}
