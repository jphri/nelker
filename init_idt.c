#include <stdint.h>

static void set_idt_gate(int n, uint32_t base, uint16_t sel, uint8_t type);

void
init_idt()
{
	extern void isr80();
	extern void __idt_flush();

	set_idt_gate(0x80, (uint32_t)isr80, 0x08, 0x8E);

	__idt_flush();
}

struct idt_entry {
   uint16_t offset_1;
   uint16_t selector;
   uint8_t  zero;
   uint8_t  type_attributes;
   uint16_t offset_2;
} __attribute__((packed));

static struct idt_entry entries[256];

void 
set_idt_gate(int num, uint32_t base, uint16_t sel, uint8_t type) 
{
	entries[num].offset_1 = (base & 0xFFFF);
	entries[num].offset_2 = (base >> 16) & 0xFFFF;
	entries[num].selector = sel;
	entries[num].zero = 0;
	entries[num].type_attributes = type;
}

struct idt_ptr {
	uint16_t limit;
	uint32_t offset;
} __attribute__((packed)) idt_ptr = {
	.limit = sizeof(entries),
	.offset = (uint32_t)entries
};

