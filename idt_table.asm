bits 32

global isr80
extern test_interrupt_handler

isr80:
    pushad
	mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    call test_interrupt_handler
    popad
    iretd
