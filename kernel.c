extern void idt_init();
void kernel_main(void) {
  idt_init();
  volatile char *vga = (volatile char *)0xB8000;
  const char *msg = "Hi";

  for (int i = 0; msg[i] != '\0'; i++) {
    vga[i * 2] = msg[i];
    vga[i * 2 + 1] = 0x07;
  }

  while (1)
    ;
}
