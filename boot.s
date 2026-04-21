.set ALIGN, 1<<0
.set MEM,   1<<1
.set FLAGS, ALIGN | MEM

.set MAGIC,    0x1BADB002
.set CHECKSUM, -(MAGIC + FLAGS)

/* Multiboot header */
.section .multiboot
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

.section .text
.global _start
.extern kernel_main

_start:
    mov $stack_top, %esp
    call kernel_main

hang:
    hlt
    jmp hang

.section .bss
.align 16
stack_bottom:
    .skip 16384
stack_top:
