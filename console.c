#include <stdint.h>

uint16_t __inb(uint16_t port);
uint16_t __outb(uint16_t port, uint16_t v);

static uint16_t x = 0;
static uint16_t y = 0;

static void move_cursor(uint16_t x, uint16_t y);
static void scroll();
static void kwrite_console(char s);

void
init_console()
{
	__outb(0x3D4, 0x0A);
	__outb(0x3D5, (__inb(0x3D5) & 0xC0) | 14);
	__outb(0x3D4, 0x0B);
	__outb(0x3D5, (__inb(0x3D5) & 0xE0) | 15);

	for(uint16_t *i = (uint16_t*)0xB8000; i < (uint16_t*)(0xB8000 + 80 * 25); i++)
		*i = 0x0F00;

	move_cursor(0, 0);
}

void
print(const char *s)
{
	while(*s) {
		kwrite_console(*s++);
	}
}

void
kwrite_console(char s)
{
	static volatile uint16_t *buffer = (volatile uint16_t*)0xB8000;

	switch(s) {
	case '\n':
		y++;
		x = 0;

		while(y >= 25) {
			scroll();
			y--;
		}
		break;
	default:
		if(x == 80) {
			y++;
			x = 0;
		}
		while(y >= 25) {
			scroll();
			y--;
		}
		buffer[x++ + y * 80] = s | 0x0F00;
	}

	move_cursor(x, y);
}

void
scroll()
{
	static volatile uint16_t *buffer = (volatile uint16_t*)0xB8000;
	for(int i = 0; i < 80 * 24; i++) {
		buffer[i] = buffer[i + 80];
	}

	for(int i = 80 * 24; i < 80 * 25; i++) {
		buffer[i] = 0x0F00;
	}
}

void 
move_cursor(uint16_t x, uint16_t y)
{
	uint16_t s = y * 80 + x;
	__outb(0x3D4, 0x0F);
	__outb(0x3D5, (uint8_t)(s & 0xFF));
	__outb(0x3D4, 0x0E);
	__outb(0x3D5, (uint8_t)((s >> 8) & 0xFF));
}
