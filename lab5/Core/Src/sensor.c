/*
 * sensor.c
 *
 *  Created on: Nov 16, 2025
 *      Author: Admin
 */

#include "sensor.h"

void InitSensor(Sensor_Typedef* Sensor){

	uint8_t cmd = BH1750_POWER_ON;
	HAL_I2C_Master_Transmit(Sensor->hi2c, Sensor->address, &cmd, 1, HAL_MAX_DELAY);

	cmd = BH1750_RESET;
	HAL_I2C_Master_Transmit(Sensor->hi2c, Sensor->address, &cmd, 1, HAL_MAX_DELAY);

	cmd = BH1750_CONT_HIGH_RES_MODE;
	HAL_I2C_Master_Transmit(Sensor->hi2c, Sensor->address, &cmd, 1, HAL_MAX_DELAY);
}


float ReadValue(Sensor_Typedef* Sensor){
	uint8_t buffer8t[2];

	HAL_I2C_Master_Receive(Sensor->hi2c, Sensor->address, buffer8t, 2, HAL_MAX_DELAY);

	uint16_t buffer16t = (buffer8t[0] << 8 | buffer8t[1]);
	float output = buffer16t / 1.2f;

	return output;
}
