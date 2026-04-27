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
.global idt_descriptor
.extern kernel_main
.extern idt

_start:
    mov $stack_top, %esp
    lgdt gdt_descriptor
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %ss
    ljmp $0x08, $next
    next:
        push %ebx
        call kernel_main

hang:
    hlt
    jmp hang

.section .bss
.align 16
stack_bottom:
    .skip 16384
stack_top:

.section .data

gdt:
    .quad 0x0000000000000000
    .quad 0x00cf9a000000ffff
    .quad 0x00cf92000000ffff
gdt_end:
gdt_descriptor:
    .word (gdt_end - gdt - 1)  
    .long gdt


.section .data
idt_descriptor:
    .word (256 * 8 - 1)
    .long idt
idt_end:

.global timer_stub
timer_stub:
    pusha
    call timer_handler
    popa
    iret

.global keyboard_stub
keyboard_stub:
    pusha
    call keyboard_handler
    popa
    iret

