#ifndef SERIAL_H
#define SERIAL_H

#include <stdint.h>

void serial_init();
void write_char(char c);
void serial_write_str(const char *str);

#endif
