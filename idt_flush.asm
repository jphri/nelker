bits 32

global __idt_flush
extern idt_ptr

__idt_flush:
	lidt [idt_ptr]
	ret

