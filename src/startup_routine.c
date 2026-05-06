#include "main.h"
#include "expander.h"
#include "led.h"


void startup_routine()
{
	uint8_t cmd[2] = {3, 0xFF};
	EXP_ADDR(i2c_send_to(g_expander_addr, cmd, 2, &g_i2c_status));
	cmd[0] = 2;
	for (uint16_t i = 0; i < 400; i++)
	{
		led_check_state();
		cmd[1] = (i < 300 ? 0x0F : 0xFF) & g_led_i2c_states;
		EXP_ADDR(i2c_send_to(g_expander_addr, cmd, 2, &g_i2c_status));
		_delay_ms(10);
	}
}
