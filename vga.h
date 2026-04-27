#include <stdint.h>
extern int row;
extern int col;
extern void vga_init();
extern void backspace();
extern void display(const char *str);
extern void newline();
extern void display_hex(uint32_t val);
