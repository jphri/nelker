bits 32

section .text

global __inb
global __outb

__inb:
	mov dx, [esp + 4]
	xor eax, eax
	in al, dx
	ret

__outb:
	mov dx, [esp + 4]
	mov al, [esp + 8]
	out dx, al
	ret

