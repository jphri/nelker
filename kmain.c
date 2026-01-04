#include <stdint.h>

void init_gdt();
void init_idt();
void move_cursor(uint16_t x, uint16_t y);
void init_console();
void print(const char *s);

void 
kmain()
{
	init_gdt();
	init_idt();
	init_console();

	for(int i = 0; i < 5; i++)
		print("Hello, world!\n");
}

