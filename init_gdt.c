#include <stdint.h>

struct gdt_entry {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_middle;
    uint8_t  access;
    uint8_t  granularity;
    uint8_t  base_high;
} __attribute__((packed));

struct gdt_ptr {
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

static struct gdt_entry entries[3] = {0};

static void gdt_set_gate(int i, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran);

void
init_gdt()
{
	extern void __gdt_flush();

	gdt_set_gate(1, 0x00, 0xFFFFFFFF, 0x9A, 0xCF);
	gdt_set_gate(2, 0x00, 0xFFFFFFFF, 0x92, 0xCF);

	__gdt_flush();
}

void 
gdt_set_gate(int num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) 
{
	entries[num].base_low    = (base & 0xFFFF);
	entries[num].base_middle = (base >> 16) & 0xFF;
	entries[num].base_high   = (base >> 24) & 0xFF;

	entries[num].limit_low   = (limit & 0xFFFF);
	entries[num].granularity = (limit >> 16) & 0x0F;

	entries[num].granularity |= gran & 0xF0;
	entries[num].access      = access;
}

struct gdt_ptr   gp = {
	.base  = (uint32_t)&entries[0],
	.limit = sizeof(entries) - 1
};
