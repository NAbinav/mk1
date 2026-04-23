#include "vga.h"

char scancode_to_ascii[] = {
    0,   0,   '1',  '2', '3',  '4', '5', '6',  '7', '8', '9', '0',
    '-', '=', '\b', 0,   'q',  'w', 'e', 'r',  't', 'y', 'u', 'i',
    'o', 'p', '[',  ']', '\n', 0,   'a', 's',  'd', 'f', 'g', 'h',
    'j', 'k', 'l',  ';', '\'', '`', 0,   '\\', 'z', 'x', 'c', 'v',
    'b', 'n', 'm',  ',', '.',  '/', 0,   0,    0,   ' '};

void backspace() {
  if (col > 0) {
    col--;
  } else if (row > 0) {
    row--;
    col = 79;
  } else {
    return;
  }

  volatile char *vga = (volatile char *)0xB8000;
  int index = (row * 80 + col) * 2;

  vga[index] = ' ';
  vga[index + 1] = 0x07;
  return;
}
