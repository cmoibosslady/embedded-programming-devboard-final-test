#include "main.h"
#include "i2c.h"
#include "uart.h"
#include "spi.h"
#include "rtc.h"
#include "expander.h"
#include "d7s.h"
#include "adc.h"
#include "temperature.h"
#include "led.h"
#include "button.h"
#include "rgb.h"


void init()
{
	i2c_init();
	uart_init();
	spi_init();
	expander_init();
	adc_init();
	temperature_init();
	led_init();
	button_init();
	d7s_init();
	rgb_init();
	mode_init();
}

void init_clear_interrupt()
{
	SET(EIFR, INTF0);
	SET(PCIFR, PCIF2);
}
