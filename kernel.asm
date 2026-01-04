bits 32

MBALIGN  equ  1 << 0
MEMINFO  equ  1 << 1
MBFLAGS  equ  MBALIGN | MEMINFO
MAGIC    equ  0x1BADB002
CHECKSUM equ -(MAGIC + MBFLAGS)

section .multiboot
align 4
	dd MAGIC
	dd MBFLAGS
	dd CHECKSUM

global _start

section .bss
align 16
stack_bottom:
	resb 16384
stack_top:

section .text
extern kmain

_start:
	mov esp, stack_top
	mov ebp, esp

	mov [multiboot_info], ebx
	mov [multiboot_check], eax
	
	call kmain
	int 0x80

halt:
	hlt
	jmp halt

section .data

global multiboot_info
global multiboot_check

multiboot_info:
	dd 0x00

multiboot_check:
	dd 0x00
