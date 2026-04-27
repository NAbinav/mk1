#include "vga.h"
#include <stdint.h>
int row = 0;
int col = 0;

void vga_init() {
  row = 2;
  col = 0;
}
void newline() {
  row++;
  col = 0;
}

void display(const char *str) {
  volatile char *vga = (volatile char *)0xB8000;
  for (int i = 0; str[i] != '\0'; i++) {
    if (str[i] == '\n') {
      newline();
      continue;
    }
    vga[(row * 80 + col) * 2] = str[i];
    vga[(row * 80 + col) * 2 + 1] = 0x07;
    col++;
    if (col >= 80)
      newline();
  }
}

void display_hex(uint32_t val) {
  char *digits = "0123456789ABCDEF";
  if (val == 0) {
    display("0x0");
    return;
  }
  char buf[9];
  buf[0] = '0';
  buf[1] = 'x';
  buf[8] = '\0';
  int i = 7;
  while (val > 0) {
    buf[i--] = digits[val & 0xF];
    val >>= 4;
  }
  display(buf + i + 1);
}
