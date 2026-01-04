#include <stdint.h>

void print(const char *s);

void
test_interrupt_handler()
{
	print("Test interrupt!\n");
}
