/*
 * sensor.h
 *
 *  Created on: Nov 16, 2025
 *      Author: Admin
 */

#ifndef INC_SENSOR_H_
#define INC_SENSOR_H_

#include "stm32f7xx_hal.h"

#define BH1750_POWER_ON  0x01
#define BH1750_RESET     0x07
#define BH1750_CONT_HIGH_RES_MODE 0x10

typedef struct{
	I2C_HandleTypeDef* hi2c;
	uint8_t address;
	float value;
} Sensor_Typedef;

void InitSensor(Sensor_Typedef* Sensor);
float ReadValue(Sensor_Typedef* Sensor);



#endif /* INC_SENSOR_H_ */
