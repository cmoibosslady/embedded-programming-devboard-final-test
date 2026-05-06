#include "main.h"

int main()
{
	init();
	startup_routine();
	init_clear_interrupt();
	sei();
	while (1) { input_set_time(); }
}
