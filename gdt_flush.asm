section .text
global __gdt_flush
extern gp

__gdt_flush:
	lgdt [gp]

	mov ax, 0x10        
	mov ds, ax
	mov es, ax
	mov fs, ax
	mov gs, ax
	mov ss, ax

jmp 0x08:.flush_cs
	.flush_cs:
	ret

