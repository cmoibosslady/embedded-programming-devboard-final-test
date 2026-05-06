#include "main.h"
#include "i2c.h"
#include "rtc.h"


#define ADDR_TEMP_SENSOR 0x38

uint8_t check_sensor_calibration(uint8_t status_cmd)
{
	i2c_send_byte_to(ADDR_TEMP_SENSOR, status_cmd, &g_i2c_status); // Send "get status" command to the sensor
	uint8_t data;
	i2c_receive_from(ADDR_TEMP_SENSOR, I2C_NACK, &data, 1, &g_i2c_status); // Get the response from the sensor
	return (GET_VALUE(data, 3));
}

void temperature_init()
{
	uint8_t init_cmd[3] = {0xBE, 0x08, 0x00};
	const uint8_t status_cmd = 0x71;
	while (!check_sensor_calibration(status_cmd)) {
		i2c_send_to(ADDR_TEMP_SENSOR, init_cmd, 3, &g_i2c_status);
		_delay_ms(10); // Time needed by the sensor for initialization
	}
}

uint8_t *temperature_measure()
{
	uint8_t measure_cmd[3] = {0xAC, 0x33, 0x00};
	static uint8_t measure_response[7];
	const uint8_t status_cmd = 0x71;
	
	static uint8_t sec = -1; if (sec == (uint8_t)-1) sec = rtc_get_seconds() - 3;
	uint8_t new_sec = rtc_get_seconds();
	if ((uint8_t)(new_sec - sec) < 3) return measure_response;
	sec = new_sec;

	i2c_send_to(ADDR_TEMP_SENSOR, measure_cmd, 3, &g_i2c_status);
	i2c_stop();
	do {
		_delay_ms(80); // Time needed by the sensor for measurement
		i2c_send_byte_to(ADDR_TEMP_SENSOR, status_cmd, &g_i2c_status);
		i2c_receive_from(ADDR_TEMP_SENSOR, I2C_NACK, measure_response, 1, &g_i2c_status);
	} while (GET_VALUE(measure_response[0], 7));
	i2c_receive_from(ADDR_TEMP_SENSOR, I2C_NACK, measure_response, 7, &g_i2c_status);
	return measure_response;
}

uint16_t temperature_c_update()
{
	uint8_t *measures = temperature_measure();
	uint32_t temp_raw = ((uint32_t)(measures[3] & 0x0F) << 16) | ((uint32_t)measures[4] << 8) | measures[5];
	return temp_raw / 5242.88 - 49.5;
}

uint16_t temperature_f_update() { return temperature_c_update() * 9 / 5.0 + 32.5; }

uint16_t temperature_humidity_update()
{
	uint8_t *measures = temperature_measure();
	uint32_t hum_raw = ((uint32_t)measures[1] << 12) | ((uint32_t)measures[2] << 4) | (measures[3] >> 4);
	return hum_raw / 10485.76 + 0.5;
}
